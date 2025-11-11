#pragma once
#include <string>
#include "Metadata.h"


enum class CRStatus { PENDING, APPROVED, REJECTED };


struct ChangeRequest {
int id{0};
std::string productId;
std::string targetVersion; // proposed version
std::string changeDesc;
CRStatus status{CRStatus::PENDING};
Metadata meta;


ChangeRequest() = default;
ChangeRequest(int i, const std::string &pid, const std::string &tver, const std::string &desc, const Metadata &m)
: id(i), productId(pid), targetVersion(tver), changeDesc(desc), meta(m) {}


std::string serialize() const;
static ChangeRequest deserialize(const std::string &line);
};