#include "Metadata.h"
#include <sstream>
#include <vector>
#include <string>


std::string escapePipe(const std::string &s) {
std::string r;
for (char c : s) {
if (c == '|') r += "\\|";
else r += c;
}
return r;
}


std::string unescapePipe(const std::string &s) {
std::string r;
for (size_t i = 0; i < s.size(); ++i) {
if (s[i] == '\\' && i + 1 < s.size() && s[i+1] == '|') { r += '|'; ++i; }
else r += s[i];
}
return r;
}


std::string Metadata::serialize() const {
std::ostringstream oss;
oss << escapePipe(author) << "|" << escapePipe(timestamp) << "|" << escapePipe(description);
return oss.str();
}


Metadata Metadata::deserialize(const std::string &line) {
std::vector<std::string> parts;
std::string cur;
bool esc = false;
for (size_t i = 0; i < line.size(); ++i) {
char c = line[i];
if (c == '\\' && i + 1 < line.size() && line[i+1] == '|') { cur += '|'; ++i; }
else if (c == '|') { parts.push_back(cur); cur.clear(); }
else cur += c;
}
parts.push_back(cur);
Metadata m;
if (parts.size() > 0) m.author = parts[0];
if (parts.size() > 1) m.timestamp = parts[1];
if (parts.size() > 2) m.description = parts[2];
return m;
}