#pragma once
#include <string>
#include <vector>
#include "Metadata.h"
#include "BOMItem.h"


struct Version {
std::string version; // e.g., v1.0
Metadata meta;
std::vector<BOMItem> bom;


Version() = default;
Version(const std::string &v, const Metadata &m) : version(v), meta(m) {}


std::string serialize() const; // multi-line block
static Version deserialize(const std::vector<std::string> &blockLines);
};