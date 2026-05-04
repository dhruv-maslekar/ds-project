#ifndef TRIE_H
#define TRIE_H

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd = false;
};

class Trie {
private:
    TrieNode* root;

    void dfs(TrieNode* node, string current, vector<string>& results, unordered_set<string>& seen) {
        if (results.size() >= 5) return;

        if (node->isEnd && seen.insert(current).second)
            results.push_back(current);

        for (auto& p : node->children) {
            dfs(p.second, current + p.first, results, seen);
        }
    }

    int editDistance(string a, string b) {
        int n = a.size(), m = b.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1));

        for (int i = 0; i <= n; i++) dp[i][0] = i;
        for (int j = 0; j <= m; j++) dp[0][j] = j;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (a[i-1] == b[j-1])
                    dp[i][j] = dp[i-1][j-1];
                else
                    dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
            }
        }
        return dp[n][m];
    }

    void collectAllWords(TrieNode* node, string current, vector<string>& words) {
        if (node->isEnd)
            words.push_back(current);

        for (auto& p : node->children) {
            collectAllWords(p.second, current + p.first, words);
        }
    }

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(string word) {
        TrieNode* node = root;
        for (char c : word) {
            if (!node->children[c])
                node->children[c] = new TrieNode();
            node = node->children[c];
        }
        node->isEnd = true;
    }

    vector<string> autocomplete(string prefix) {
        TrieNode* node = root;

        for (char c : prefix) {
            if (!node->children[c])
                return {};
            node = node->children[c];
        }

        vector<string> results;
        unordered_set<string> seen;

        dfs(node, prefix, results, seen);
        return results;
    }

    vector<string> typoSuggestions(string word, int maxEdits = 1) {
        vector<string> words;
        collectAllWords(root, "", words);

        vector<string> results;

        for (auto& w : words) {
            if (editDistance(word, w) <= maxEdits) {
                results.push_back(w);
                if (results.size() >= 5) break;
            }
        }

        return results;
    }
};

#endif