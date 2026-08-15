// Yusuf Pisan pisan@uw.edu
// 17 Jan 2021

// BST class
// Creates a BST to store values
// Uses Node which holds the data

#include "bstmap.h"
#include <cassert>

using namespace std;

// copy constructor
BSTMap::BSTMap(const BSTMap &bst) { root = copyHelper(bst.root); }

// creates a deep copy of tree by using recursion to copy nodes
BSTMap::Node *BSTMap::copyHelper(const Node *node) {
  if (node == nullptr) {
    return nullptr;
  }
  Node *newNode = new Node{node->data, nullptr, nullptr};
  newNode->left = copyHelper(node->left);
  newNode->right = copyHelper(node->right);
  return newNode;
}

// given an array of length n
// create a tree to have all items in that array
// with the minimum height (uses same helper as rebalance)
BSTMap::BSTMap(const vector<value_type> &v) {
  root = buildBalancedTree(v, 0, static_cast<int>(v.size()) - 1);
}

// builds balanced bst from vector by recursively selecting the mid as the root
BSTMap::Node *BSTMap::buildBalancedTree(const vector<value_type> &nodes,
                                        int start, int end) {
  if (start > end) {
    return nullptr;
  }

  int mid = (start + end) / 2;

  Node *root = new Node{nodes[mid], nullptr, nullptr};

  root->left = buildBalancedTree(nodes, start, mid - 1);
  root->right = buildBalancedTree(nodes, mid + 1, end);

  return root;
}

// destructor
BSTMap::~BSTMap() { clear(); }

// delete all nodes in tree
void BSTMap::clear() {
  clearHelper(root);
  root = nullptr;
}
// recursivley deletes all nodes in bst one by one
void BSTMap ::clearHelper(Node *node) {
  if (node == nullptr) {
    return;
  }

  clearHelper(node->left);
  clearHelper(node->right);

  delete node;
}

// true if no nodes in BST
bool BSTMap::empty() const { return root == nullptr; }

// Number of nodes in BST
int BSTMap::size() const { return sizeHelper(root); }

// recursively counts number of nodes in bst
int BSTMap::sizeHelper(const Node *node) const {
  if (node == nullptr) {
    return 0;
  }

  return 1 + sizeHelper(node->left) + sizeHelper(node->right);
}

// true if item is in BST
bool BSTMap::contains(const key_type &key) const {
  return containsHelper(root, key);
}

// true if key is found in tree
bool BSTMap::containsHelper(const Node *node, const key_type &key) const {
  if (node == nullptr) {
    return false;
  }
  if (key == node->data.first) { // check curr node
    return true;
  }
  if (key < node->data.first) {
    return containsHelper(node->left, key); // checks left child
  }
  return containsHelper(node->right, key); // checks right child
}

// If k matches the key returns a reference to its value
// If k does not match any key, inserts a new element
// with that key and returns a reference to its mapped value.
BSTMap::mapped_type &BSTMap::operator[](const key_type &k) {
  return insertOrFind(root, k);
}
// finds value for key or inserts new key with default value and returns
// reference
BSTMap::mapped_type &BSTMap ::insertOrFind(Node *&node, const key_type &k) {
  if (node == nullptr) {
    node = new Node{value_type(k, 0), nullptr, nullptr};
    return node->data.second;
  }

  if (k < node->data.first) {
    return insertOrFind(node->left, k);
  }
  if (k > node->data.first) {
    return insertOrFind(node->right, k);
  }

  return node->data.second;
}

// returns a vector of key-value pairs that partially match the key
// Main function used by autocomplete
// Might traverse both left and right subbranches of a node
// Example: getall("hel")
// Return: { (hello, 10), (help, 20)}
vector<BSTMap::value_type> BSTMap::getAll(const key_type &k) const {
  vector<value_type> v;
  getAllHelper(root, k, v);
  return v;
}

// returns all key value pairs where the key starts with the prefix
void BSTMap::getAllHelper(const Node *node, const key_type &prefix,
                          vector<value_type> &matches) const {
  if (node == nullptr) {
    return;
  }
  if (node->data.first.compare(0, prefix.size(), prefix) == 0) {
    matches.push_back(node->data);

    getAllHelper(node->left, prefix, matches);
    getAllHelper(node->right, prefix, matches);

  } else if (node->data.first < prefix) {
    getAllHelper(node->right, prefix, matches);
  } else {
    getAllHelper(node->left, prefix, matches);
  }
}

// 0 if empty, 1 if only root, otherwise
// height of root is max height of subtrees + 1
int BSTMap::height() const { return getHeight(root); }

// height of a Node, nullptr is 0, root is 1, static, no access to 'this'
// helper function to height(), used by printVertical
int BSTMap::getHeight(const Node *n) {
  if (n == nullptr) {
    return 0;
  }

  int leftHeight = getHeight(n->left);
  int rightHeight = getHeight(n->right);
  return 1 + max(leftHeight, rightHeight);
}

// same as contains, but returns 1 or 0
// compatibility with std::map
size_t BSTMap::count(const string &k) const {
  return static_cast<size_t>(contains(k)); // converts bool to int
}

// inorder traversal: left-root-right
// takes a function that takes a single parameter of type T
void BSTMap::inorder(void visit(const value_type &item)) const {
  inOrderHelper(root, visit);
}

// helper function for inorder - traverses bst in sorted order using recursion
void BSTMap::inOrderHelper(const Node *node,
                           void visit(const value_type &item)) const {
  if (node == nullptr) {
    return;
  }

  inOrderHelper(node->left, visit);

  visit(node->data);
  inOrderHelper(node->right, visit);
}
// preorder traversal: root-left-right
void BSTMap::preorder(void visit(const value_type &item)) const {
  preOrderHelper(root, visit);
}

// helper for preOrder
void BSTMap::preOrderHelper(const Node *node,
                            void visit(const value_type &item)) const {
  if (node == nullptr) {
    return;
  }
  visit(node->data);
  preOrderHelper(node->left, visit);
  preOrderHelper(node->right, visit);
}

// postorder traversal: left-right-root
void BSTMap::postorder(void visit(const value_type &item)) const {
  postOrderHelper(root, visit);
}

// helper for postorder
void BSTMap::postOrderHelper(const Node *node,
                             void visit(const value_type &item)) const {
  if (node == nullptr) {
    return;
  }
  postOrderHelper(node->left, visit);
  postOrderHelper(node->right, visit);
  visit(node->data);
}

// balance the BST by saving all nodes to a vector inorder
// and then recreating the BST from the vector
void BSTMap::rebalance() {
  collectedNodes.clear();
  inorder(collectNodes); // traverses tree in sorted order and collects each
                         // node
  clear();
  root = buildBalancedTree(collectedNodes, 0,
                           static_cast<int>(collectedNodes.size() - 1));
}

// adds node's key value pair to collectedNodes vector
vector<BSTMap::value_type> BSTMap::collectedNodes;
void BSTMap::collectNodes(const value_type &item) {
  collectedNodes.push_back(item);
}

// trees are equal if they have the same structure
// AND the same item values at all the nodes
bool BSTMap::operator==(const BSTMap &other) const {
  return isEqual(root, other.root);
}

// helper for == operator
bool BSTMap::isEqual(const Node *node1, const Node *node2) const {
  if (node1 == nullptr && node2 == nullptr) {
    return true;
  }
  if (node1 == nullptr || node2 == nullptr) {
    return false;
  }
  if (node1->data != node2->data) {
    return false;
  }
  return isEqual(node1->left, node2->left) &&
         isEqual(node1->right, node2->right);
}

// not == to each other
bool BSTMap::operator!=(const BSTMap &other) const { return !(*this == other); }
