#include <sstream>
#include <string>
#include <fstream>
#include <iostream>
#include <set>
#include <unordered_map>


int main(int argc, char* argv[]){

    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }
    
    std::ifstream infile(argv[1]);

    std::string line;

    std::unordered_map<int,int> m;

    while (std::getline(infile, line)){
        int x = atoi(line.c_str());

        if(m.find(x) != m.end())
            m[x]++;
        else
            m[x]=1;
    }


    std::set<std::pair<int,int>> occ_num;

    for (auto iter = m.begin(); iter != m.end(); iter++){
        occ_num.insert({iter->second, iter->first});
    }

    auto p = occ_num.end();
    int first = (--p)->second;
    int second = (--p)->second;
    int third = (--p)->second;

    std::cout<<"product max "<<first * second * third<<std::endl;

    auto s = occ_num.begin();
    first = s->second;
    second = (++s)->second;
    third = (++s)->second;

    std::cout<<"product min "<<first * second * third<<std::endl;

}



