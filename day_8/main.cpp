#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <iterator>
#include <climits>
#include <algorithm>
#include <cmath>


char get_char(const std::string& seed, int64_t pos){

    int64_t m = (int64_t)seed.size();

    while(pos>m){

        //we estimate the step that generated this position (derived from the formulae for the sum of the first n numbers: n(n+1)/2)
        int64_t n = std::ceil((std::sqrt(1 + (pos-m)<<3) - 1)/2);

        int64_t prev = m + n*(n-1)/2; //number of elements up to the previous copy (with window n-1)
        int64_t offset = pos - prev; //position of the current symbol inside the range with n numbers

        //pos = n - 1 + n - offset: n-1 is where we start to copy for the current subsequece (with length n), since we reverse it, 
        //we have a match in position  n -offset -1 (instead of just + offset) 
        pos = 2*n - 2 - offset;
    }

    return seed[pos];
}




int main(int argc, char* argv[]){


    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }

    std::ifstream infile(argv[1]);
    std::string line;

    std::string seed;
    int start = 0;
    int length = 0;

    
    //PARSE THE INPUT
    while(std::getline(infile, line)){

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        int i=line.size()-1;
        while(i>0 && line[i]!=' '){
            i--;
        }
        std::string word = line.substr(i+1, line.size()-1-i);

        if(line.find("Seed")!=std::string::npos){
            seed = word;
        }
        else if(line.find("start")!=std::string::npos){
            start = atoi(word.c_str());
        }
        else if(line.find("length")!=std::string::npos){
            length = atoi(word.c_str());
        }
    }

    std::cout<<"seed "<<seed<<std::endl;
    std::cout<<"start "<<start<<std::endl;
    std::cout<<"length "<<length<<std::endl;

    //COMPUTE THE PASSWORD
    
    std::string pass;

    for(int i=0; i<length; i++)
        pass.push_back(get_char(seed, start+i-1)); //-1 because indexes starts fr0m 1

    std::cout<<"password "<<pass<<std::endl;


    //************** PART 2 ****************

    uint64_t start_2 = start + 100000000000000;
    pass.clear();

    for(int i=0; i<length; i++)
        pass.push_back(get_char(seed, start_2+i-1));//-1 because indexes starts fr0m 1

    std::cout<<"password "<<pass<<std::endl;






    return 0;

}
