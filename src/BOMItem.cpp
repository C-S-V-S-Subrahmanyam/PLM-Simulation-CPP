#include "BOMItem.h"
#include <sstream>


std::string BOMItem::serialize() const {
std::ostringstream oss;
oss << partId << "~" << name << "~" << quantity;
return oss.str();
}


BOMItem BOMItem::deserialize(const std::string &line) {
BOMItem b;
size_t p1 = line.find('~');
if (p1 == std::string::npos) return b;
size_t p2 = line.find('~', p1+1);
if (p2 == std::string::npos) return b;
b.partId = line.substr(0, p1);
b.name = line.substr(p1+1, p2 - p1 - 1);
b.quantity = std::stoi(line.substr(p2+1));
return b;
}