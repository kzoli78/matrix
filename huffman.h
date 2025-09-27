#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <stdexcept>

std::pair<std::string, std::unordered_map<char, std::string>> huffman_encode(const std::string& text);
std::string huffman_decode(const std::string& encoded, const std::unordered_map<char, std::string>& table);
std::string serialize_table(const std::unordered_map<char, std::string>& table);
std::unordered_map<char, std::string> deserialize_table(const std::string& serialized);

#endif
