#pragma once
#include <string>


struct BOMItem {
std::string partId;
std::string name;
int quantity{1};


BOMItem() = default;
BOMItem(const std::string &p, const std::string &n, int q) : partId(p), name(n), quantity(q) {}


std::string serialize() const;
static BOMItem deserialize(const std::string &line);
};