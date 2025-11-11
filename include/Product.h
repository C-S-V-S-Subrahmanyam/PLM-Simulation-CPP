#pragma once
#include <string>
#include <vector>
#include "Version.h"


struct Product {
std::string productId; // unique id
std::string name;
std::vector<Version> versions; // history, last element is current


Product() = default;
Product(const std::string &id, const std::string &n) : productId(id), name(n) {}


void addVersion(const Version &v) { versions.push_back(v); }
const Version* currentVersion() const { return versions.empty() ? nullptr : &versions.back(); }


std::string serialize() const; // multi-block
static Product deserialize(const std::vector<std::string> &blockLines);
};