#include "debug.h"

#include <iostream>

#include "trie_node.h"

void print_dfs(const TrieNode *root, std::string &input) {
  if (root->complete_) {
    std::cout << input << std::endl;
  }
  for (int i = 0; i < 26; i++) {
    if (root->children_[i] == nullptr) {
      continue;
    }
    input += (char)(i + 0x61);
    print_dfs(root->children_[i], input);
    input.pop_back();
  }
}

void print_trie(const TrieNode *root) {
  std::string input;
  print_dfs(root, input);
}
