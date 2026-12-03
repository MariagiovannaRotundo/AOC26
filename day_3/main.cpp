#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>


int main(int argc, char* argv[]){

    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }
    
    std::ifstream infile(argv[1]);
    std::string line;
    std::getline(infile, line); 

    std::vector<std::vector<char>> m(line.size());

    do {
       
        for(int i=0; i<line.size(); i++){
            m[i].push_back(line[i]);
            
        }
       
    } while (std::getline(infile, line));

    int count = 0;

    for(int i= 0; i<m.size(); i++){
        for(int j=0; j<m[i].size(); j++){
            if(m[i][j] == '#'){//found the first corner of the square: search for the second
                
                for(int k = i+1; k<m.size() && j+k-i < m[i].size(); k++){ //search in the next columns the second corner
                    if(m[k][j] == '#' && m[k][j+k-i] == '#' && m[i][j+k-i]=='#'){//found the second square and check also the other 2
                        count++;
                    }
                }
            }
        }
    }

    std::cout<<"count "<<count<<std::endl;


    //analysis rotation
    for(int i= 0; i<m.size(); i++){
        for(int j=0; j<m[i].size(); j++){
            if(m[i][j] == '#'){//found the first corner of the square : start rotation

                for(int r=1; r<=i && j+r<m[i].size(); r++){//for each rotation degree
                    for(int k = i+1; k<m.size() && j+r+k-i < m[i].size(); k++){ //search in the next columns the second corner
                        if(m[k][j+r] == '#' && m[k-r][j+r+k-i] == '#' && m[i-r][j+k-i]=='#'){//found the second square and check also the other 2
                            count++;
                        }
                    }
                }
            }
        }
    }

    std::cout<<"new count "<<count<<std::endl;

    return 0;

}



