#include "Product.h"
#include <sstream>


std::string Product::serialize() const {
std::ostringstream oss;
oss << "PRODUCT:" << productId << "|" << name << "\n";
for (const auto &v : versions) {
oss << v.serialize();
}
oss << "ENDPRODUCT" << "\n";
return oss.str();
}


Product Product::deserialize(const std::vector<std::string> &blockLines) {
Product p;
std::vector<std::string> currentVersionBlock;
for (const auto &ln : blockLines) {
if (ln.rfind("PRODUCT:", 0) == 0) {
std::string rest = ln.substr(8);
size_t pos = rest.find('|');
if (pos != std::string::npos) {
p.productId = rest.substr(0, pos);
p.name = rest.substr(pos+1);
}
} else if (ln.rfind("VERSION:", 0) == 0) {
if (!currentVersionBlock.empty()) {
// shouldn't happen normally
currentVersionBlock.clear();
}
currentVersionBlock.push_back(ln);
} else if (ln == "ENDVERSION") {
currentVersionBlock.push_back(ln);
// deserialize this version
Version v = Version::deserialize(currentVersionBlock);
p.versions.push_back(v);
currentVersionBlock.clear();
} else if (!currentVersionBlock.empty()) {
currentVersionBlock.push_back(ln);
}
}
return p;
}