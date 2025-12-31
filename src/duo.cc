#include <cstring>
#include <fstream>
#include <iostream>

#include "debug.h"
#include "trie_node.h"
#include "words_alpha.h"

void load_trie_node(TrieNode *root, char const *word) {
  int len = strlen(word);
  for (int i = 0; i < len; i++) {
    int idx = word[i] - 0x61;
    if (root->children_[idx] == nullptr) {
      root->children_[idx] = new TrieNode;
    }
    root = root->children_[idx];
  }
  root->complete_ = true;
}

TrieNode *read_file() {
  TrieNode *root = new TrieNode;
  for (int i = 0; i < kEnglishWords.size(); i++) {
    load_trie_node(root, kEnglishWords[i]);
  }
  return root;
}

void t9_solve(const std::string &input, int idx, const TrieNode *root,
              std::string &working, std::vector<std::string> &results) {
  if (root == nullptr)
    return;
  if (idx >= input.size()) {
    if (root->complete_) {
      results.push_back(working);
    }
    return;
  }
  int number = input[idx] - 0x30;
  if (number < 2 || number > 9) {
    t9_solve(input, idx + 1, root, working, results);
    return;
  }

  int offset = number > 7 ? 1 : 0;
  int width = 3;
  if (number == 7 || number == 9) {
    width = 4;
  }
  for (int i = 0; i < width; i++) {
    char letter = (0x61 + 3 * (number - 2) + i + offset);
    working += letter;
    t9_solve(input, idx + 1, root->children_[letter - 0x61], working, results);
    working.pop_back();
  }
}

std::vector<std::string> t9_solve(const std::string &input,
                                  const TrieNode *root) {
  std::vector<std::string> results;
  std::string working;
  t9_solve(input, 0, root, working, results);
  return results;
}

int main(int argc, char **argv) {
  TrieNode *root = read_file();
  std::string t9_input;
  std::cout << "Enter a T9 string: " << std::endl;
  std::cin >> t9_input;
  std::vector<std::string> results = t9_solve(t9_input, root);
  for (const std::string &result : results) {
    std::cout << result << std::endl;
  }
}
