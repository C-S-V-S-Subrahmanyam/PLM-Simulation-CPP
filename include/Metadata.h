#pragma once
#include <string>


struct Metadata {
std::string author;
std::string timestamp; // ISO-like string
std::string description;


Metadata() = default;
Metadata(const std::string &a, const std::string &t, const std::string &d) : author(a), timestamp(t), description(d) {}


// serialize as a single-line pipe-separated record
std::string serialize() const;
static Metadata deserialize(const std::string &line);
};