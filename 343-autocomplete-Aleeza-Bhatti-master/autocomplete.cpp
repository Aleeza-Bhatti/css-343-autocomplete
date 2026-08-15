#include "autocomplete.h"
#include <algorithm>
#include <fstream>
#include <iostream>

using namespace std;

void testBSTAll();

// Reads file, skips first line, ignores whitespace, stores key with their value
// (phrases & weight)
void Autocomplete::readFile(const string &fileName) {
  ifstream ifs(fileName);
  if (!ifs.is_open()) {
    cerr << "Error: Can't open file " << fileName << endl;
    return;
  }

  string query;
  int weight;

  getline(ifs, query); // skip first line
  while (ifs >> weight) {
    ifs.ignore(); // ignore spaces
    getline(ifs, query);
    phrases[query] = weight;
  }
  ifs.close();
  // cout << phrases << endl;
}

// sorts key-value pairs by their weight
bool Autocomplete::sortByWeight(const BSTMap::value_type &a,
                                const BSTMap::value_type &b) {
  return a.second > b.second;
}

// retreives all terms matching prefix and sorts based on weight
vector<BSTMap::value_type>
Autocomplete::complete(const BSTMap::key_type &prefix) const {
  vector<BSTMap::value_type> v = phrases.getAll(prefix);
  // sorts based off logic in sortByWeight
  std::sort(v.begin(), v.end(), Autocomplete::sortByWeight);

  return v;
}