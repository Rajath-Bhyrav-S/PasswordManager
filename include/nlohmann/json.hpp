// Extremely small self-contained JSON subset sufficient for this project:
// Supports only { "key": { "username":"...", "password":"..." }, ... }
// and string primitive values. Parsing is naive and not production-ready.
// For real projects, use the official nlohmann/json single header.
#pragma once
#include <map>
#include <string>
#include <variant>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <cctype>

namespace nlohmann {
class json {
    using object_t = std::map<std::string, json>;
    using var_t = std::variant<std::nullptr_t, std::string, object_t>;
    var_t data_ = nullptr;
public:
    json() = default;
    json(std::initializer_list<std::pair<const std::string, json>> init) {
        object_t obj; for (auto &p : init) obj[p.first] = p.second; data_ = std::move(obj);
    }
    json(const std::string &s): data_(s) {}
    json & operator[](const std::string &k) {
        if (!std::holds_alternative<object_t>(data_)) data_ = object_t{};
        return std::get<object_t>(data_)[k];
    }
    const json & at(const std::string &k) const {
        const auto &obj = std::get<object_t>(data_); return obj.at(k);
    }
    template<typename T> T get() const { if constexpr (std::is_same_v<T,std::string>) { return std::get<std::string>(data_); } }
    std::string dump() const {
        if (std::holds_alternative<std::string>(data_)) {
            std::ostringstream oss; oss << '"';
            for(char c: std::get<std::string>(data_)) { if(c=='"'||c=='\\') oss<<'\\'; oss<<c; }
            oss << '"'; return oss.str();
        }
        if (std::holds_alternative<object_t>(data_)) {
            std::ostringstream oss; oss << '{'; bool first=true; for(auto &kv: std::get<object_t>(data_)) { if(!first) oss<<','; first=false; oss<<'"'<<kv.first<<'"'<<":"<<kv.second.dump(); } oss<<'}'; return oss.str();
        }
        return "null";
    }
    auto begin() const { return std::get<object_t>(data_).begin(); }
    auto end() const { return std::get<object_t>(data_).end(); }

    static json parse(const std::string &s) { size_t i=0; return parseValue(s,i); }
private:
    static void skipWs(const std::string &s, size_t &i){ while(i<s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i; }
    static json parseValue(const std::string &s, size_t &i) {
        skipWs(s,i);
        if (i>=s.size()) throw std::runtime_error("Unexpected end");
        if (s[i]=='{') return parseObject(s,i);
        if (s[i]=='"') return parseString(s,i);
        if (s.compare(i,4,"null")==0) { i+=4; return json(); }
        throw std::runtime_error("Unsupported JSON token");
    }
    static json parseString(const std::string &s, size_t &i) {
        if (s[i] != '"') throw std::runtime_error("Expected string");
        ++i; std::string out; while(i<s.size()) { char c=s[i++]; if(c=='"') break; if(c=='\\') { if(i>=s.size()) throw std::runtime_error("Bad escape"); char e=s[i++]; if(e=='"'||e=='\\') out.push_back(e); else if(e=='n') out.push_back('\n'); else out.push_back(e); } else out.push_back(c); }
        return json(out);
    }
    static json parseObject(const std::string &s, size_t &i) {
        if (s[i] != '{') throw std::runtime_error("Expected object");
        ++i; object_t obj; skipWs(s,i); if (i<s.size() && s[i]=='}') { ++i; json j; j.data_=std::move(obj); return j; }
        while(true) {
            skipWs(s,i); if (s[i] != '"') throw std::runtime_error("Expected key string");
            std::string key = parseString(s,i).get<std::string>();
            skipWs(s,i); if (s[i++] != ':') throw std::runtime_error("Expected colon");
            json val = parseValue(s,i);
            obj.emplace(std::move(key), std::move(val));
            skipWs(s,i);
            if (s[i]=='}') { ++i; break; }
            if (s[i++]!=',') throw std::runtime_error("Expected comma");
        }
    #if defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
    #endif
    json j; j.data_ = std::move(obj); return j;
    #if defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    }
};
}
