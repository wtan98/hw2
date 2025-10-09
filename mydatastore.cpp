#include <string>
#include <set>
#include <vector>
#include <iostream>
#include <iomanip>
#include <map>
#include "mydatastore.h"
#include "product.h"
#include "user.h"
#include "util.h"

MyDataStore::MyDataStore(){
}

MyDataStore::~MyDataStore(){
  //delete all users
  for (unsigned int i = 0; i < users_.size(); i++){
    delete users_[i]; 
  }

  //delete all products
  for (unsigned int i = 0; i < products_.size(); i++){
    delete products_[i]; 
  }
} 

void MyDataStore::addProduct(Product* p){
  products_.push_back(p); 
}

void MyDataStore::addUser(User* u){
  users_.push_back(u); 
}

std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type){

  //case 1: there are no terms
  if (terms.size() == 0){
    hits_.clear();
    return hits_; 
  }
  
  //case 2: there are terms to search
  std::set<Product*> tempSet;

  //case 2a: first term
  for (unsigned int i = 0; i < products_.size(); i++){
    bool foundProduct = false; 
    std::set<std::string> productKeywords = products_[i]->keywords();

    //check if keyword has term 1 and append product to set
    for (std::set<std::string>::iterator it = productKeywords.begin(); it != productKeywords.end(); it++){
      if (convToLower(*it) == terms[0]){
        foundProduct = true; 
      }
    }
    //we found product with term 1 
    if (foundProduct){
      tempSet.insert(products_[i]);
    }
  }

  //case 2b: other terms remaining
  for (unsigned int i = 1; i < terms.size(); i++){
    std::set<Product*> otherSet;

    for (unsigned int j = 0; j < products_.size(); j++){
      std::set<std::string> productKeywords = products_[j]->keywords();
      bool foundProduct = false;

      //check if keywords have the other terms and append it to set
      for (std::set<std::string>::iterator it = productKeywords.begin(); it != productKeywords.end(); it++){
        if (convToLower(*it) == terms[i]){
          foundProduct = true; 
        }
      }
      if (foundProduct){
        otherSet.insert(products_[j]);
      }
    }

    if (type != 0){ //search OR; everything
      tempSet = setUnion(tempSet, otherSet);
    }
    else{ //search AND
      tempSet = setIntersection(tempSet, otherSet);
    }
  }

  hits_.clear(); 
  for (std::set<Product*>::iterator it = tempSet.begin(); it != tempSet.end(); it++){
    hits_.push_back(*it); //copy from tempSet to hits_ 
  }
  
  return hits_; 
}

void MyDataStore::dump(std::ostream& ofile){
  //dump all users and products
  ofile<<"<products>"<<std::endl;
  for (unsigned int i = 0; i < products_.size(); i++){
    products_[i]-> dump(ofile); 
  }
  ofile<<"</products>"<<std::endl; 
  
  ofile<<"<users>"<<std::endl; 
  for (unsigned int i = 0; i < users_.size(); i++){
    users_[i]->dump(ofile);
  }
  ofile<<"</users>"<<std::endl; 
}

void MyDataStore::add(std::string uName, int n){
  //return case: user does not exist
  User* foundUser = NULL; 
  for (unsigned int i = 0; i < users_.size(); i++){
    if(users_[i]->getName() == uName){
      foundUser = users_[i];
      break; 
    }
  }
  if (foundUser == NULL){
    std::cout <<"Invalid request"<< std::endl;
    return; 
  }
  
  //return case: n is not in range of products
  if(n < 1 || n > (int)(hits_.size())){
    std::cout <<"Invalid request"<< std::endl;
    return; 
  }

  Product* productToAdd = hits_[n-1];
  userItems_[uName].push_back(productToAdd); 
} 

void MyDataStore::viewCart(std::string uName){
  User* foundUser = NULL; 
  for (unsigned int i = 0; i < users_.size(); i++){
    if(users_[i]->getName() == uName){
      foundUser = users_[i];
      break; 
    }
  }
  if (foundUser == NULL ){
    std::cout <<"Invalid username"<< std::endl;
    return; 
  }

  //go through all the items and displayString
  std::vector<Product*>& items = userItems_[uName];
  
  for (unsigned int i = 0; i < items.size(); i++){
    std::cout << "Item " << i+1 << std::endl; 
    std::cout << items[i]->displayString() << std::endl; 
  }
} 

void MyDataStore::buyCart(std::string uName){
  //return case: there is no cart or no uName found
  User* foundUser = NULL; 
  for (unsigned int i = 0; i < users_.size(); i++){
    if(users_[i]->getName() == uName){
      foundUser = users_[i];
      break; 
    }
  }
  if (foundUser == NULL ){
    std::cout <<"Invalid username"<< std::endl;
    return; 
  }

  std::vector<Product*>& items = userItems_[uName]; 
  for (unsigned int i = 0; i < items.size(); ){
    Product* product = items[i];
    double price = product->getPrice();

    //if in-stock and can buy then remove from items vector and update 
    if (foundUser->getBalance() >= price && product->getQty() > 0){
      product->subtractQty(1);
      foundUser->deductAmount(price);
      items.erase(items.begin() + i); //remove item from items
    }
    //out of stock (move to next item)
    else{
      i++; 
    }
  }
}