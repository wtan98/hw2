#include <string>
#include <set>
#include <iostream>
#include "book.h"
#include "util.h"
#include <iomanip>

using namespace std; 

Book::Book(string name, double price, int qty, string isbn, string author)
  : Product("book", name, price, qty)
{
  isbn_ = isbn; 
  author_ = author; 
}

Book::~Book(){}

set<string> Book::keywords() const{
  set<string> fullWord; 
  set<string> wordsFromName = parseStringToWords(name_); 
  set<string> wordsFromAuthor = parseStringToWords(author_);
  
  fullWord = setUnion(wordsFromAuthor, wordsFromName);
  fullWord.insert(isbn_); //also add isbn 
  return fullWord; 
} 

string Book::displayString() const{
  string fullStr = name_ + "\n" + "Author: " + author_ + " ISBN: " + isbn_ + "\n" + to_string(price_) + " " + to_string(qty_) + " left."; 
  return fullStr; 
}

  
void Book::dump(std::ostream& os) const
{
  os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << isbn_ << "\n" << author_ << endl;
}