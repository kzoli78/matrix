#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <stdexcept>

// Node structure for Huffman tree
struct HuffmanNode {
    char ch;
    size_t freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char c, size_t f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    HuffmanNode(HuffmanNode* l, HuffmanNode* r) : ch(0), freq(l->freq + r->freq), left(l), right(r) {}
};

// Comparator for priority queue
struct CompareNode {
    bool operator()(HuffmanNode* a, HuffmanNode* b) {
        return a->freq > b->freq;
    }
};

// Recursive helper to build codes
void buildCodes(HuffmanNode* node, const std::string& prefix,
                std::unordered_map<char, std::string>& table) {
    if (!node) return;
    if (!node->left && !node->right) {
        table[node->ch] = prefix.empty() ? "0" : prefix; // handle single-char case
    } else {
        buildCodes(node->left, prefix + "0", table);
        buildCodes(node->right, prefix + "1", table);
    }
}

// Free tree
void freeTree(HuffmanNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

// ------------------ ENCODER ------------------
std::pair<std::string, std::unordered_map<char, std::string>>
huffman_encode(const std::string& text) {
    if (text.empty()) return {"", {}};

    // Count frequencies
    std::unordered_map<char, size_t> freq;
    for (char c : text) freq[c]++;

    // Build priority queue
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, CompareNode> pq;
    for (auto& [ch, f] : freq) {
        pq.push(new HuffmanNode(ch, f));
    }

    // Build tree
    while (pq.size() > 1) {
        HuffmanNode* a = pq.top(); pq.pop();
        HuffmanNode* b = pq.top(); pq.pop();
        pq.push(new HuffmanNode(a, b));
    }

    HuffmanNode* root = pq.top();

    // Build code table
    std::unordered_map<char, std::string> table;
    buildCodes(root, "", table);

    // Encode string
    std::string encoded;
    encoded.reserve(text.size() * 2);
    for (char c : text) {
        encoded += table[c];
    }

    freeTree(root);
    return {encoded, table};
}

// ------------------ DECODER ------------------
std::string huffman_decode(const std::string& encoded,
                           const std::unordered_map<char, std::string>& table) {
    if (encoded.empty() || table.empty()) return "";

    // Invert table
    std::unordered_map<std::string, char> reverse;
    for (auto& [ch, code] : table) {
        reverse[code] = ch;
    }

    std::string decoded;
    std::string buffer;
    for (char bit : encoded) {
        buffer.push_back(bit);
        if (reverse.count(buffer)) {
            decoded.push_back(reverse[buffer]);
            buffer.clear();
        }
    }
    return decoded;
}

// ------------------ SERIALIZATION OF THE HUFFMAN TABLE ------------------
std::string serialize_table(const std::unordered_map<char, std::string>& table) {
    std::string serialized;
    for (auto& [ch, code] : table) {
        serialized += std::to_string(int(ch)) + ":" + code + ";"; // serialize char as its int value
    }
    return serialized;
}

// ------------------ DESERIALIZATION OF THE HUFFMAN TABLE ------------------
std::unordered_map<char, std::string> deserialize_table(const std::string& serialized) {
    std::unordered_map<char, std::string> table;

    size_t start = 0;
    while (start < serialized.size()) {
        size_t colon_pos = serialized.find(':', start);
        size_t semicolon_pos = serialized.find(';', start);

        if (colon_pos == std::string::npos || semicolon_pos == std::string::npos) {
            throw std::runtime_error("Invalid serialized table format.");
        }

        // Extract the char (converted from integer)
        char ch = static_cast<char>(std::stoi(serialized.substr(start, colon_pos - start)));
        std::string code = serialized.substr(colon_pos + 1, semicolon_pos - colon_pos - 1);

        table[ch] = code;
        start = semicolon_pos + 1;
    }

    return table;
}
