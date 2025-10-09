#ifndef MYDATASTORE_H
#define MYDATASTORE_H

#include <string>
#include <set>
#include <vector>
#include <map>
#include "product.h"
#include "user.h"
#include "util.h"
#include "datastore.h"




class MyDataStore: public DataStore {
public:
    MyDataStore(); 
    ~MyDataStore();

    void addProduct(Product* p);
    void addUser(User* u);
    
    std::vector<Product*> search(std::vector<std::string>& terms, int type);

    void dump(std::ostream& ofile);

    void add(std::string uName, int n); 
    void viewCart(std::string uName); 
    void buyCart(std::string uName); 


private:
  std::vector<User*> users_; 
  std::vector<Product*> products_; 
  std::map<std::string, std::vector<Product*>> userItems_;
  std::vector<Product*> hits_;  
};

#endif
