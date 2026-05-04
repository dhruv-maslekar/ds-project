#include "trie.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <queue>
#include <cctype>

using namespace std;

string cleanWord(string word) {
    string result;
    for (char c : word) {
        if (isalnum(c))
            result += tolower(c);
    }
    return result;
}

vector<pair<int,int>> rankResults(string query, vector<string>& docs) {
    priority_queue<pair<int,int>> pq;

    for (int i = 0; i < docs.size(); i++) {
        int freq = 0;
        size_t pos = docs[i].find(query);

        while (pos != string::npos) {
            freq++;
            pos = docs[i].find(query, pos + 1);
        }

        if (freq > 0)
            pq.push({freq, i});
    }

    vector<pair<int,int>> results;

    while (!pq.empty()) {
        results.push_back(pq.top());
        pq.pop();
    }

    return results;
}

int main() {

    vector<string> docs;
    ifstream file("data.txt");
    string line;

    while (getline(file, line)) {
        if (!line.empty()) {
            if (line.back() == '\r')
                line.pop_back();
            docs.push_back(line);
        }
    }
    file.close();

    Trie trie;

    for (auto& doc : docs) {
        stringstream ss(doc);
        string word;

        while (ss >> word) {
            word = cleanWord(word);
            if (!word.empty())
                trie.insert(word);
        }
    }

    string query;
    cin >> query;
    query = cleanWord(query);

    string corrected = "";

    auto ranked = rankResults(query, docs);

    // TYPO FALLBACK
    if (ranked.empty()) {
        auto typo = trie.typoSuggestions(query, 1);

        if (!typo.empty()) {
            corrected = typo[0];
            ranked = rankResults(corrected, docs);

            cout << "DidYouMean:" << corrected << endl;
        }
    }

    string active_query = corrected.empty() ? query : corrected;

    // suggestions
    auto suggestions_raw = trie.autocomplete(active_query);

    unordered_set<string> unique;
    vector<string> suggestions;

    for (auto &s : suggestions_raw) {
        if (unique.insert(s).second)
            suggestions.push_back(s);
    }

    cout << "Suggestions:" << endl;
    for (auto &s : suggestions)
        cout << s << endl;

    cout << "Ranked Results:" << endl;
    for (auto &r : ranked)
        cout << docs[r.second] << endl;

    return 0;
}