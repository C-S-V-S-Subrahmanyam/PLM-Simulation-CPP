#pragma once
#include <string>
#include <map>
#include <vector>
#include "Product.h"
#include "ChangeRequest.h"


// Simple file-backed manager. Files created in ./data/
class PLMManager {
public:
PLMManager(const std::string &dataDir = "data");
~PLMManager();


// product lifecycle
bool addProduct(const Product &p);
bool saveAll();
bool loadAll();


// change requests
int raiseChangeRequest(const ChangeRequest &cr);
bool approveChangeRequest(int crId, const std::string &approver);
bool rejectChangeRequest(int crId, const std::string &approver, const std::string &reason);


// queries
std::vector<std::string> listProducts() const;
const Product* getProduct(const std::string &productId) const;
std::vector<ChangeRequest> listChangeRequests() const;


private:
std::string dataDirectory;
std::map<std::string, Product> products;
std::map<int, ChangeRequest> changes;
int nextCRId{1};


bool ensureDataDir() const;
void loadProductsFromFile();
void saveProductsToFile() const;
void loadChangesFromFile();
void saveChangesToFile() const;
};