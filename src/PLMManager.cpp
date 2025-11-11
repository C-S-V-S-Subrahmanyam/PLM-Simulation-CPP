#include "PLMManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

PLMManager::PLMManager(const std::string &dataDir) : dataDirectory(dataDir) {
    ensureDataDir();
    loadAll();
}

PLMManager::~PLMManager() {
    saveAll();
}

bool PLMManager::addProduct(const Product &p) {
    if (products.find(p.productId) != products.end()) return false;
    products[p.productId] = p;
    return true;
}

bool PLMManager::saveAll() {
    saveProductsToFile();
    saveChangesToFile();
    return true;
}

bool PLMManager::loadAll() {
    loadProductsFromFile();
    loadChangesFromFile();
    return true;
}

int PLMManager::raiseChangeRequest(const ChangeRequest &cr) {
    ChangeRequest newCR = cr;
    newCR.id = nextCRId++;
    changes[newCR.id] = newCR;
    return newCR.id;
}

bool PLMManager::approveChangeRequest(int crId, const std::string &approver) {
    auto it = changes.find(crId);
    if (it == changes.end()) return false;
ChangeRequest &cr = it->second;
if (cr.status != CRStatus::PENDING) return false;
cr.status = CRStatus::APPROVED;
// apply change: for simplicity, create a new Version for the target product
auto pit = products.find(cr.productId);
if (pit == products.end()) return false;
Product &p = pit->second;
Version nv(cr.targetVersion, Metadata(approver, "", cr.changeDesc));
// For demo: copy current BOM and append a note in metadata
const Version* cur = p.currentVersion();
if (cur) nv.bom = cur->bom;
// append a BOM item to reflect change (if changeDesc contains 'add:' or 'remove:' we could parse)
// simple heuristic: if changeDesc contains 'add:' expect format 'add:PartId|Name|Qty'
const std::string &cd = cr.changeDesc;
if (cd.rfind("add:", 0) == 0) {
std::string payload = cd.substr(4);
size_t p1 = payload.find('|');
size_t p2 = payload.find('|', p1+1);
if (p1 != std::string::npos && p2 != std::string::npos) {
std::string part = payload.substr(0, p1);
std::string name = payload.substr(p1+1, p2-p1-1);
int q = std::stoi(payload.substr(p2+1));
nv.bom.emplace_back(part, name, q);
}
}
p.addVersion(nv);
saveProductsToFile();
saveChangesToFile();
return true;
}


bool PLMManager::rejectChangeRequest(int crId, const std::string &approver, const std::string &reason) {
auto it = changes.find(crId);
if (it == changes.end()) return false;
ChangeRequest &cr = it->second;
if (cr.status != CRStatus::PENDING) return false;
cr.status = CRStatus::REJECTED;
cr.meta.author = approver;
cr.meta.description = reason;
saveChangesToFile();
return true;
}


std::vector<std::string> PLMManager::listProducts() const {
std::vector<std::string> out;
for (const auto &kv : products) out.push_back(kv.first + " : " + kv.second.name);
return out;
}


const Product* PLMManager::getProduct(const std::string &productId) const {
auto it = products.find(productId);
if (it == products.end()) return nullptr;
return &it->second;
}


std::vector<ChangeRequest> PLMManager::listChangeRequests() const {
std::vector<ChangeRequest> out;
for (const auto &kv : changes) out.push_back(kv.second);
return out;
}

bool PLMManager::ensureDataDir() const {
    try {
        std::filesystem::create_directories(dataDirectory);
        return true;
    } catch (...) {
        return false;
    }
}

void PLMManager::loadProductsFromFile() {
    std::ifstream file(dataDirectory + "/products.txt");
    if (!file.is_open()) return;
    
    std::string line;
    std::vector<std::string> blockLines;
    
    while (std::getline(file, line)) {
        if (line == "---") {
            if (!blockLines.empty()) {
                Product p = Product::deserialize(blockLines);
                products[p.productId] = p;
                blockLines.clear();
            }
        } else {
            blockLines.push_back(line);
        }
    }
    
    if (!blockLines.empty()) {
        Product p = Product::deserialize(blockLines);
        products[p.productId] = p;
    }
}

void PLMManager::saveProductsToFile() const {
    std::ofstream file(dataDirectory + "/products.txt");
    if (!file.is_open()) return;
    
    for (const auto &kv : products) {
        file << kv.second.serialize() << "---\n";
    }
}

void PLMManager::loadChangesFromFile() {
    std::ifstream file(dataDirectory + "/changes.txt");
    if (!file.is_open()) return;
    
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            ChangeRequest cr = ChangeRequest::deserialize(line);
            changes[cr.id] = cr;
            if (cr.id >= nextCRId) nextCRId = cr.id + 1;
        }
    }
}

void PLMManager::saveChangesToFile() const {
    std::ofstream file(dataDirectory + "/changes.txt");
    if (!file.is_open()) return;
    
    for (const auto &kv : changes) {
        file << kv.second.serialize() << "\n";
    }
}