/*
 * Filename: Storage.h
 * Contains: 
 *
 */

#ifndef STORAGE_H
#define STORAGE_H

//Data structures
#include <string>
#include <vector>
#include <unordered_map>

#include <iostream>
#include <fstream>
#include <random>

#include <filesystem>
namespace fs = std::filesystem;

class Storage {
public:
        
    Storage(std::string dirName);

    std::string nextWord(std::string from);

private:

    //Construction helpers
    bool is_text_file(const fs::path& path);
    std::vector<std::string> read_text_files(const std::string& input_directory);
    void hash_file(std::string file);
    std::string strip(std::string x);
    void insert_edge(std::string from, std::string to);
    void insert_vertex(std::string from, std::string to);


    struct Edge{
        std::string wordTo;
    };

    struct Vertex{
        std::string wordFrom;
        int size;
        std::vector<Edge> edges;
    };

    std::unordered_map<std::string, Vertex> table;

};

#endif
