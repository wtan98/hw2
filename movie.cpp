#include <string>
#include <set>
#include <iostream>
#include "movie.h"
#include "util.h"

using namespace std; 

Movie::Movie(string name, double price, int qty, string genre, string rating)
  : Product("movie", name, price, qty)
{
  genre_ = genre; 
  rating_ = rating; 
}

Movie::~Movie(){}

set<string> Movie::keywords() const{
  set<string> fullWord = parseStringToWords(name_); 
  fullWord.insert(convToLower(genre_));

  return fullWord; 
} 

string Movie::displayString() const{
  string fullStr = name_ + "\n" + "Genre: " + genre_ + " Rating: " + rating_ + "\n" + to_string(price_) + " " + to_string(qty_) + " left."; 
  return fullStr; 
}

  
void Movie::dump(std::ostream& os) const
{
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << genre_ << "\n" << rating_ << endl;
}