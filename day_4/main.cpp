#include <sstream>
#include <string>
#include <fstream>
#include <iostream>
#include <set>
#include <iterator>

int main(int argc, char* argv[]){

    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }
    
    std::ifstream infile(argv[1]);
    std::string line;
    
    int cost = 0;

    while(std::getline(infile, line)){

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        std::set<char> seen_char;

        for(int i=0; i<line.size(); i++){
            if(line[i] != '?'){
                seen_char.insert(line[i]);
            }
        }

        //if seen_char == 0 o 1 -> solved!
        if(seen_char.size() == 0 || seen_char.size() == 1){
            cost++;
            continue; //next line
        }

        //more deep analysis of the sequence
        //pattern is at least equal to the number of symbols
        int p = seen_char.size(); 

        int i = p;
        int j = 0;

        std::string pattern = line.substr(0, p);

        while(i<line.length() && p<=line.length()){

            if(j< pattern.size()){
                if(line[i]=='?' || (pattern[j]!='?' && line[i] == pattern[j])){
                    i++;
                    j++;
                }
                else{
                    if(pattern[j]=='?'){
                        pattern[j] = line[i];
                        j++;
                        i++;
                    }
                    else{ //pattern[j]!='?' && line[i] != pattern[j]: not valid pattern
                        p++;
                        j = 0;
                        i = p;
                        pattern = line.substr(0, p);
                    }
                }
            }
            else{
                j = 0;
            }
        }
        //found the pattern
        cost += p;
    } 

    std::cout<<"cost "<<cost<<std::endl;


    // ********** PART 2 **********
    // we just create a single line merging all the input lines and apply the same algorithm above

    std::ifstream infile2(argv[1]);
    std::string input = "";

    //merge the lines
    while(std::getline(infile2, line)){

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        input.append(line);
    }

    std::set<char> seen_char;

    for(int i=0; i<input.size(); i++){
        if(input[i] != '?'){
            seen_char.insert(input[i]);
        }
    }

    //if seen_char == 0 o 1 -> solved!
    if(seen_char.size() == 0 || seen_char.size() == 1){
        cost++;
    }

    //more deep analysis of the sequence
    //pattern is at least equal to the number of symbols
    int p = seen_char.size(); 

    int i = p;
    int j = 0;

    std::string pattern = input.substr(0, p);

    while(i<input.length() && p<=input.length()){

        if(j< pattern.size()){
            if(input[i]=='?' || (pattern[j]!='?' && input[i] == pattern[j])){
                i++;
                j++;
            }
            else{
                if(pattern[j]=='?'){
                    pattern[j] = input[i];
                    j++;
                    i++;
                }
                else{ //pattern[j]!='?' && line[i] != pattern[j]: not valid pattern
                    p++;
                    j = 0;
                    i = p;
                    pattern = input.substr(0, p);
                }
            }
        }
        else{
            j = 0;
        }
    }
    
    //found the pattern
    cost = p;
    std::cout<<"new cost "<<cost<<std::endl;


    return 0;
}