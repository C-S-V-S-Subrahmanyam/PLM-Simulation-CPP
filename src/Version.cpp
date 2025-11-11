#include "Version.h"
#include <sstream>


std::string Version::serialize() const {
std::ostringstream oss;
oss << "VERSION:" << version << "\n";
oss << "META:" << meta.serialize() << "\n";
for (const auto &b : bom) {
oss << "BOM:" << b.serialize() << "\n";
}
oss << "ENDVERSION" << "\n";
return oss.str();
}


Version Version::deserialize(const std::vector<std::string> &blockLines) {
Version v;
for (const auto &ln : blockLines) {
if (ln.rfind("VERSION:", 0) == 0) v.version = ln.substr(8);
else if (ln.rfind("META:", 0) == 0) v.meta = Metadata::deserialize(ln.substr(5));
else if (ln.rfind("BOM:", 0) == 0) v.bom.push_back(BOMItem::deserialize(ln.substr(4)));
}
return v;
}