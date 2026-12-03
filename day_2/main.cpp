#include <sstream>
#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int get_number(char x){
    if(x == 'r') return 1;
    if(x == 'o') return 2;
    if(x == 'y') return 3;
    if(x == 'g') return 4;
    if(x == 'b') return 5;
    if(x == 'v') return 6;

    return 0;
}


int main(int argc, char* argv[]){

    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }
    
    std::ifstream infile(argv[1]);
    std::string line;
    std::getline(infile, line);

    std::string input = "r"; //the robot always starts from a previous 'r';
    input.append(line);


    int d = 0;

    for(int i=1; i<input.length(); i++){

        if(input[i] == input[i-1]){
            d += 6;
            continue;
        }

        if(get_number(input[i]) - get_number(input[i-1]) > 0){
            d += get_number(input[i]) - get_number(input[i-1]);
        }
        else{
            d += get_number(input[i]) - get_number(input[i-1]) +6;
        }
    }


    std::cout<<"distance "<<d<<std::endl;



    //rearrange 
    d = 0;

    std::unordered_map<int, int> map;

    for(int i=0; i<input.size(); i++){
        map[input[i]]++; //if map[input[i]] does not exists c++ put 0 by default
    }

    std::vector<char> alphabet = {'r', 'v', 'b', 'g','y', 'o'};
    int last = 0;
    for(int i=0; i<alphabet.size(); i++){
        int occ = map[alphabet[i]];

        if(occ>0){ 
            d += (occ-1)*6;

            if(i >0){
                d += 5 - (i - last) +1;
                last = i;
            }
        }
    }

    std::cout<<"max distance "<<d<<std::endl;
    

    return 0;

}



