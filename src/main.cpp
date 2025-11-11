#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <string>
#include <limits>
#include <vector>
#include "PLMManager.h"


static std::string nowISO() {
    using namespace std::chrono;
    auto t = system_clock::now();
    std::time_t tt = system_clock::to_time_t(t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%SZ", std::gmtime(&tt));
    return std::string(buf);
}


void printMenu() {
std::cout << "\nPLM Simulation Menu:\n";
std::cout << "1) Create product\n";
std::cout << "2) Add version to product\n";
std::cout << "3) List products\n";
std::cout << "4) Show product details\n";
std::cout << "5) Raise change request\n";
std::cout << "6) List change requests\n";
std::cout << "7) Approve change request\n";
std::cout << "8) Reject change request\n";
std::cout << "9) Quit\n";
std::cout << "Choose: ";
}


int main() {
PLMManager mgr("data");
bool running = true;
while (running) {
printMenu();
int choice; if (!(std::cin >> choice)) break;
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
if (choice == 1) {
std::string id, name, author, desc;
std::cout << "Enter Product ID (unique): "; std::getline(std::cin, id);
std::cout << "Enter Product name: "; std::getline(std::cin, name);
std::cout << "Author: "; std::getline(std::cin, author);
std::cout << "Initial description: "; std::getline(std::cin, desc);
            Product p(id, name);
            Version v("1.0", Metadata(author, nowISO(), desc));
            p.addVersion(v);
            if (mgr.addProduct(p)) {
                std::cout << "Product created successfully!\n";
            } else {
                std::cout << "Failed to create product (ID may already exist).\n";
            }
        } else if (choice == 2) {
            std::string pid, ver, author, desc;
            std::cout << "Enter Product ID: "; std::getline(std::cin, pid);
            std::cout << "Enter new version: "; std::getline(std::cin, ver);
            std::cout << "Author: "; std::getline(std::cin, author);
            std::cout << "Description: "; std::getline(std::cin, desc);
            
            const Product* prod = mgr.getProduct(pid);
            if (!prod) {
                std::cout << "Product not found.\n";
                continue;
            }
            
            Version nv(ver, Metadata(author, nowISO(), desc));
            Product updatedProd = *prod;
            updatedProd.addVersion(nv);
            mgr.addProduct(updatedProd); // This will update existing
            std::cout << "Version added successfully!\n";
            
        } else if (choice == 3) {
            auto products = mgr.listProducts();
            std::cout << "\nProducts:\n";
            for (const auto& p : products) {
                std::cout << "  " << p << "\n";
            }
            
        } else if (choice == 4) {
            std::string pid;
            std::cout << "Enter Product ID: "; std::getline(std::cin, pid);
            const Product* p = mgr.getProduct(pid);
            if (!p) {
                std::cout << "Product not found.\n";
                continue;
            }
            
            std::cout << "\nProduct: " << p->name << " (ID: " << p->productId << ")\n";
            std::cout << "Versions:\n";
            for (const auto& v : p->versions) {
                std::cout << "  v" << v.version << " by " << v.meta.author 
                         << " (" << v.meta.timestamp << ")\n";
                std::cout << "    " << v.meta.description << "\n";
                std::cout << "    BOM items: " << v.bom.size() << "\n";
            }
            
        } else if (choice == 5) {
            std::string pid, tver, desc, author;
            std::cout << "Enter Product ID: "; std::getline(std::cin, pid);
            std::cout << "Target version: "; std::getline(std::cin, tver);
            std::cout << "Change description: "; std::getline(std::cin, desc);
            std::cout << "Requestor: "; std::getline(std::cin, author);
            
            ChangeRequest cr(0, pid, tver, desc, Metadata(author, nowISO(), ""));
            int crId = mgr.raiseChangeRequest(cr);
            std::cout << "Change request raised with ID: " << crId << "\n";
            
        } else if (choice == 6) {
            auto crs = mgr.listChangeRequests();
            std::cout << "\nChange Requests:\n";
            for (const auto& cr : crs) {
                std::cout << "  CR" << cr.id << " [";
                if (cr.status == CRStatus::PENDING) std::cout << "PENDING";
                else if (cr.status == CRStatus::APPROVED) std::cout << "APPROVED";
                else std::cout << "REJECTED";
                std::cout << "] " << cr.productId << " -> v" << cr.targetVersion << "\n";
                std::cout << "    " << cr.changeDesc << "\n";
            }
            
        } else if (choice == 7) {
            int crId;
            std::string approver;
            std::cout << "Enter CR ID: "; std::cin >> crId;
            std::cin.ignore();
            std::cout << "Approver name: "; std::getline(std::cin, approver);
            
            if (mgr.approveChangeRequest(crId, approver)) {
                std::cout << "Change request approved and applied!\n";
            } else {
                std::cout << "Failed to approve change request.\n";
            }
            
        } else if (choice == 8) {
            int crId;
            std::string approver, reason;
            std::cout << "Enter CR ID: "; std::cin >> crId;
            std::cin.ignore();
            std::cout << "Approver name: "; std::getline(std::cin, approver);
            std::cout << "Rejection reason: "; std::getline(std::cin, reason);
            
            if (mgr.rejectChangeRequest(crId, approver, reason)) {
                std::cout << "Change request rejected!\n";
            } else {
                std::cout << "Failed to reject change request.\n";
            }
            
        } else if (choice == 9) {
            running = false;
        }
    }
    
    std::cout << "Goodbye!\n";
    return 0;
}