#include "vespera/jvm_bootstrap.hpp"
#include <cstdint>
#include <filesystem>
#include <map>
#include <utility>
#include <variant>

namespace vespera { namespace {
struct Value {
    using Array = std::vector<Value>;
    using Object = std::map<std::string, Value>;
    std::variant<std::nullptr_t, bool, double, std::string, Array, Object> data;
};
class Parser {
public:
    explicit Parser(const std::string& input) : input_(input) {}
    bool parse(Value& value, std::string& error) {
        if (input_.size() > 1024 * 1024) {
            error = "config exceeds 1 MiB";
            return false;
        }
        skip();
        if (!read_value(value, 0)) { error = error_ + " at byte " + std::to_string(pos_); return false; }
        skip();
        if (pos_ != input_.size()) { error = "trailing data at byte " + std::to_string(pos_); return false; }
        return true;
    }
private:
    const std::string& input_;
    size_t pos_ = 0;
    std::string error_;
    void skip() { while (pos_ < input_.size() && (input_[pos_] == ' ' || input_[pos_] == '\n' || input_[pos_] == '\r' || input_[pos_] == '\t')) ++pos_; }
    bool bad(const char* message) { error_ = message; return false; }
    bool literal(const char* text) {
        size_t length = 0; while (text[length]) ++length;
        if (input_.compare(pos_, length, text) != 0) return false;
        pos_ += length; return true;
    }
    bool read_value(Value& value, unsigned depth) {
        if (depth > 64) return bad("nesting limit exceeded");
        skip();
        if (pos_ >= input_.size()) return bad("unexpected end");
        const char c = input_[pos_];
        if (c == '{') return object(value, depth + 1);
        if (c == '[') return array(value, depth + 1);
        if (c == '"') { std::string s; if (!string(s)) return false; value.data = std::move(s); return true; }
        if (c == 't' && literal("true")) { value.data = true; return true; }
        if (c == 'f' && literal("false")) { value.data = false; return true; }
        if (c == 'n' && literal("null")) { value.data = nullptr; return true; }
        return number(value);
    }
    static void append_utf8(std::string& out, uint32_t cp) {
        if (cp <= 0x7f) out.push_back(static_cast<char>(cp));
        else if (cp <= 0x7ff) { out.push_back(static_cast<char>(0xc0 | (cp >> 6))); out.push_back(static_cast<char>(0x80 | (cp & 63))); }
        else if (cp <= 0xffff) { out.push_back(static_cast<char>(0xe0 | (cp >> 12))); out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 63))); out.push_back(static_cast<char>(0x80 | (cp & 63))); }
        else { out.push_back(static_cast<char>(0xf0 | (cp >> 18))); out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 63))); out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 63))); out.push_back(static_cast<char>(0x80 | (cp & 63))); }
    }
    bool hex4(uint32_t& cp) {
        cp = 0;
        for (int i = 0; i < 4; ++i) {
            if (pos_ >= input_.size()) return bad("short unicode escape");
            const char c = input_[pos_++];
            const int n = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
            if (n < 0) return bad("invalid unicode escape");
            cp = (cp << 4) | static_cast<uint32_t>(n);
        }
        return true;
    }
    bool string(std::string& out) {
        ++pos_;
        while (pos_ < input_.size()) {
            const unsigned char c = static_cast<unsigned char>(input_[pos_++]);
            if (c == '"') return true;
            if (c < 0x20) return bad("control byte in string");
            if (c != '\\') { out.push_back(static_cast<char>(c)); continue; }
            if (pos_ >= input_.size()) return bad("short escape");
            const char e = input_[pos_++];
            switch (e) {
                case '"': case '\\': case '/': out.push_back(e); break;
                case 'b': out.push_back('\b'); break;
                case 'f': out.push_back('\f'); break;
                case 'n': out.push_back('\n'); break;
                case 'r': out.push_back('\r'); break;
                case 't': out.push_back('\t'); break;
                case 'u': {
                    uint32_t cp; if (!hex4(cp)) return false;
                    if (cp >= 0xd800 && cp <= 0xdbff) {
                        if (pos_ + 2 > input_.size() || input_[pos_] != '\\' || input_[pos_ + 1] != 'u') return bad("missing low surrogate");
                        pos_ += 2; uint32_t low; if (!hex4(low)) return false;
                        if (low < 0xdc00 || low > 0xdfff) return bad("invalid low surrogate");
                        cp = 0x10000 + ((cp - 0xd800) << 10) + (low - 0xdc00);
                    } else if (cp >= 0xdc00 && cp <= 0xdfff) return bad("unexpected low surrogate");
                    append_utf8(out, cp); break;
                }
                default: return bad("invalid escape");
            }
        }
        return bad("unterminated string");
    }
    bool object(Value& value, unsigned depth) {
        ++pos_; Value::Object object; skip();
        if (pos_ < input_.size() && input_[pos_] == '}') { ++pos_; value.data = std::move(object); return true; }
        for (;;) {
            skip(); if (pos_ >= input_.size() || input_[pos_] != '"') return bad("object key must be string");
            std::string key; if (!string(key)) return false;
            skip(); if (pos_ >= input_.size() || input_[pos_++] != ':') return bad("expected colon");
            Value item; if (!read_value(item, depth)) return false;
            if (!object.emplace(std::move(key), std::move(item)).second) return bad("duplicate object key");
            skip(); if (pos_ >= input_.size()) return bad("unterminated object");
            const char c = input_[pos_++]; if (c == '}') break; if (c != ',') return bad("expected comma");
        }
        value.data = std::move(object); return true;
    }
    bool array(Value& value, unsigned depth) {
        ++pos_; Value::Array array; skip();
        if (pos_ < input_.size() && input_[pos_] == ']') { ++pos_; value.data = std::move(array); return true; }
        for (;;) {
            Value item; if (!read_value(item, depth)) return false; array.push_back(std::move(item));
            skip(); if (pos_ >= input_.size()) return bad("unterminated array");
            const char c = input_[pos_++]; if (c == ']') break; if (c != ',') return bad("expected comma");
        }
        value.data = std::move(array); return true;
    }
    bool number(Value& value) {
        const size_t start = pos_;
        if (input_[pos_] == '-') ++pos_;
        if (pos_ >= input_.size()) return bad("invalid number");
        if (input_[pos_] == '0') ++pos_;
        else {
            if (input_[pos_] < '1' || input_[pos_] > '9') return bad("invalid value");
            while (pos_ < input_.size() && input_[pos_] >= '0' && input_[pos_] <= '9') ++pos_;
        }
        if (pos_ < input_.size() && input_[pos_] == '.') {
            ++pos_; const size_t fraction = pos_;
            while (pos_ < input_.size() && input_[pos_] >= '0' && input_[pos_] <= '9') ++pos_;
            if (fraction == pos_) return bad("invalid fraction");
        }
        if (pos_ < input_.size() && (input_[pos_] == 'e' || input_[pos_] == 'E')) {
            ++pos_; if (pos_ < input_.size() && (input_[pos_] == '+' || input_[pos_] == '-')) ++pos_;
            const size_t exponent = pos_;
            while (pos_ < input_.size() && input_[pos_] >= '0' && input_[pos_] <= '9') ++pos_;
            if (exponent == pos_) return bad("invalid exponent");
        }
        try { value.data = std::stod(input_.substr(start, pos_ - start)); }
        catch (...) { return bad("number out of range"); }
        return true;
    }
};
const Value* member(const Value::Object& object, const char* key) {
    const auto it = object.find(key); return it == object.end() ? nullptr : &it->second;
}
bool required_string(const Value::Object& object, const char* key, std::string& out, std::string& error) {
    const Value* value = member(object, key);
    if (!value || !std::holds_alternative<std::string>(value->data)) { error = std::string("missing or non-string field: ") + key; return false; }
    out = std::get<std::string>(value->data);
    if (out.find('\0') != std::string::npos) { error = std::string("NUL byte in field: ") + key; return false; }
    if (out.empty()) { error = std::string("empty field: ") + key; return false; }
    return true;
}
bool string_array(const Value::Object& object, const char* key, std::vector<std::string>& out, std::string& error) {
    const Value* value = member(object, key);
    if (!value || !std::holds_alternative<Value::Array>(value->data)) { error = std::string("missing or non-array field: ") + key; return false; }
    for (const auto& item : std::get<Value::Array>(value->data)) {
        if (!std::holds_alternative<std::string>(item.data)) { error = std::string("non-string element in: ") + key; return false; }
        const auto& text = std::get<std::string>(item.data);
        if (text.find('\0') != std::string::npos) { error = std::string("NUL byte in array field: ") + key; return false; }
        out.push_back(text);
    }
    return true;
}
}
bool parse_launch_config(const std::string& json, LaunchConfig& out, std::string& error) {
    Value root; Parser parser(json);
    if (!parser.parse(root, error)) return false;
    if (!std::holds_alternative<Value::Object>(root.data)) { error = "root must be an object"; return false; }
    const auto& object = std::get<Value::Object>(root.data);
    static const char* const supported_fields[] = {
        "javaHome", "mainClass", "classpath", "jvmArgs", "gameArgs"
    };
    for (const auto& field : object) {
        bool supported = false;
        for (const char* name : supported_fields) {
            if (field.first == name) { supported = true; break; }
        }
        if (!supported) {
            error = "unsupported launch config field: " + field.first;
            return false;
        }
    }
    LaunchConfig parsed;
    std::vector<std::string> class_path_entries;
    if (!required_string(object, "javaHome", parsed.java_home, error) ||
        !required_string(object, "mainClass", parsed.main_class, error) ||
        !string_array(object, "classpath", class_path_entries, error) ||
        !string_array(object, "jvmArgs", parsed.jvm_args, error) ||
        !string_array(object, "gameArgs", parsed.game_args, error)) return false;
    if (!std::filesystem::path(parsed.java_home).is_absolute()) {
        error = "javaHome must be an absolute path"; return false;
    }
    if (parsed.java_home.find(':') != std::string::npos) {
        error = "javaHome contains the LD_LIBRARY_PATH separator"; return false;
    }
    if (parsed.main_class.find('/') != std::string::npos || parsed.main_class.find('\\') != std::string::npos) {
        error = "mainClass must use a Java binary class name, not a path"; return false;
    }
    if (class_path_entries.empty()) { error = "classpath must contain at least one jar path"; return false; }
    for (const auto& entry : class_path_entries) {
        if (entry.empty()) { error = "classpath contains an empty path"; return false; }
        if (!std::filesystem::path(entry).is_absolute()) {
            error = "each classpath entry must be an absolute app-private path"; return false;
        }
        if (entry.find(':') != std::string::npos) {
            error = "classpath entry contains the ':' path-list separator"; return false;
        }
        if (!parsed.class_path.empty()) parsed.class_path.push_back(':');
        parsed.class_path += entry;
    }
    out = std::move(parsed);
    return true;
}
}
