#include "Storage.h"

Storage::Storage(std::string dirName){

    std::vector<std::string> paths = read_text_files(dirName);

    for(size_t i = 0; i < paths.size(); i++){
        hash_file(paths.at(i));
    }

    std::cout << "Words available: " << table.size() << std::endl;

}

std::string Storage::nextWord(std::string from){

    from = strip(from);
    Vertex v = table.at(from);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, v.size - 1); // Range: [0, 10]

    int rn = dist(gen);

    return v.edges.at(rn).wordTo;

}

void Storage::hash_file(std::string file_name){

    std::ifstream file(file_name);

    std::string from = "";
    std::string to = "";

    bool done = false;
    bool period = false;
    bool exclamation = false;
    bool question = false;
    bool comma = false;
    file >> from;
    from = strip(from);
    while (not done) {

        //Filtering for periods/exclamations/questions
        if(period){
            to = ".";
            period = false;
        }
        else if(exclamation){
            to = "!";
            exclamation = false;
        }
        else if(comma){
            to = ".";
            comma = false;
        }
        else if(question){
            to = "?";
            question = false;
        }
        else{
            if(file >> to){
                if(to[to.length() - 1] == '.'){
                    period = true;
                }
                if(to[to.length() - 1] == '!'){
                    exclamation = true;
                }
                if(to[to.length() - 1] == '?'){
                    question = true;
                }
                if(to[to.length() - 1] == ','){
                    comma = true;
                }
                to = strip(to);
            }
            else{
                break;
            }
        }

        if(to == ""){
            continue;
        }
        
        if(table.find(from) != table.end()){
            insert_edge(from, to);
        }
        else{
            insert_vertex(from, to);
        }
        
        from = to;
    }

    file.close();

}

void Storage::insert_edge(std::string from, std::string to){

    Edge e;
    e.wordTo = to;
    table.at(from).edges.push_back(e);
    table.at(from).size++;

}

void Storage::insert_vertex(std::string from, std::string to){

    Edge e;
    e.wordTo = to;

    Vertex v;
    v.wordFrom = from;
    v.edges.push_back(e);
    v.size = 1;

    table.insert({from, v});

}

//Cuts out non-letters. Turns word lower-case
std::string Storage::strip(std::string x){

    bool done = false;
    int i = 0;
    int k = x.length() - 1;
    while(not done){
        if(((x[i] > 96) and (x[i] < 123)) or 
        (((x[i] > 64) and (x[i] < 91)))){
            done = true;
        }
        else{
            i++;
        }

        if(i == x.length()){
            return "";
        }

    }
    done = false;
    while(not done){
        if(((x[k] > 96) and (x[k] < 123)) or 
        (((x[k] > 64) and (x[k] < 91)))){
            done = true;
        }
        else{
            k--;
        }
    }

    std::string y = x.substr(i, k - i + 1);

    for(int j = 0; j < y.length(); j++){
        if((y[j] > 64) and (y[j] < 91)){
            y[j] = y[j] + 32;
        }
    }

    return y;

}

// Function to check if a file is a text file (basic check by extension)
bool Storage::is_text_file(const fs::path& path) {
    return path.extension() == ".txt" || path.extension() == ".cpp" ||
           path.extension() == ".h" || path.extension() == ".md" ||
           path.extension() == ".json" || path.extension() == ".csv" ||
           path.extension() == ".log";
}

// Function to read all files into vector
std::vector<std::string> Storage::read_text_files(const std::string& input_directory) {

    std::vector<std::string> file_contents;

    for (const auto& entry : fs::recursive_directory_iterator(input_directory)) {
        if (fs::is_regular_file(entry) && is_text_file(entry.path())) {
            std::ifstream file(entry.path());
            if (file) {
                file_contents.push_back(entry.path().string());
            } else {
                std::cerr << "Could not open file: " << entry.path() << "\n";
            }
        }
    }

    return file_contents;
}
