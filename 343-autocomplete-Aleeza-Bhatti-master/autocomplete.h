#ifndef AUTOCOMPLETE_H
#define AUTOCOMPLETE_H

#include "bstmap.h"

using namespace std;

class Autocomplete {
public:
  // default constructor
  Autocomplete() = default;
  // read file
  void readFile(const string &fileName);

  // returns vector of key value pairs that have a certain prefix
  vector<BSTMap::value_type> complete(const string &prefix) const;

private:
  // BST of phrases and their frequency
  BSTMap phrases;

  // sorter
  static bool sortByWeight(const BSTMap::value_type &a,
                           const BSTMap::value_type &b);
};

#endif // AUTOCOMPLETE_H
