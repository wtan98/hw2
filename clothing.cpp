#include <string>
#include <set>
#include <iostream>
#include "clothing.h"
#include "util.h"

using namespace std; 

Clothing::Clothing(string name, double price, int qty, string size, string brand)
  : Product("clothing", name, price, qty)
{
  size_ = size; 
  brand_ = brand; 
}

Clothing::~Clothing(){}

set<string> Clothing::keywords() const{
  set<string> fullWord; 
  set<string> wordsFromName = parseStringToWords(name_);
  set<string> wordsFromBrand = parseStringToWords(brand_);

  fullWord = setUnion(wordsFromName, wordsFromBrand);
  return fullWord; 
} 

string Clothing::displayString() const{
  string fullStr = name_ + "\n" + "Size: " + size_ + " Brand: " + brand_ + "\n" + to_string(price_) + " " + to_string(qty_) + " left."; 
  return fullStr; 
}

  
void Clothing::dump(std::ostream& os) const
{
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << size_ << "\n" << brand_ << endl;
}