#include "ChangeRequest.h"
#include <sstream>
#include <vector>
#include <string>


std::string statusToStr(CRStatus s) {
switch (s) {
case CRStatus::PENDING: return "PENDING";
case CRStatus::APPROVED: return "APPROVED";
case CRStatus::REJECTED: return "REJECTED";
}
return "PENDING";
}


CRStatus strToStatus(const std::string &s) {
if (s == "APPROVED") return CRStatus::APPROVED;
if (s == "REJECTED") return CRStatus::REJECTED;
return CRStatus::PENDING;
}


std::string ChangeRequest::serialize() const {
std::ostringstream oss;
// id|productId|targetVersion|status|changeDesc|meta
oss << id << "|" << productId << "|" << targetVersion << "|" << statusToStr(status) << "|" << changeDesc << "|" << meta.serialize();
return oss.str();
}


ChangeRequest ChangeRequest::deserialize(const std::string &line) {
ChangeRequest cr;
std::vector<std::string> parts;
std::string cur;
for (size_t i = 0; i < line.size(); ++i) {
char c = line[i];
if (c == '|') { parts.push_back(cur); cur.clear(); }
else cur += c;
}
parts.push_back(cur);
if (parts.size() < 6) return cr;
cr.id = std::stoi(parts[0]);
cr.productId = parts[1];
cr.targetVersion = parts[2];
cr.status = strToStatus(parts[3]);
cr.changeDesc = parts[4];
cr.meta = Metadata::deserialize(parts[5]);
return cr;
}