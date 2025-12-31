#ifndef DUOLINGO_TRIE_NODE_H_
#define DUOLINGO_TRIE_NODE_H_

class TrieNode {
public:
  explicit TrieNode() {
    for (int i = 0; i < 26; i++) {
      children_[i] = nullptr;
    }
  }
  ~TrieNode() {
    for (int i = 0; i < 26; i++) {
      if (children_[i] != nullptr) {
        delete children_[i];
      }
    }
  }

  TrieNode *children_[26];
  bool complete_ = false;
};

#endif // DUOLINGO_TRIE_NODE_H_
