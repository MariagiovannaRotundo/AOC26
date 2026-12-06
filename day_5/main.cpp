#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <unordered_set>
#include <iterator>


void convert_to_octal(std::string& x){

    std::string s = "";
    int v = atoi(x.c_str());

    while(v > 0){
        s.push_back(v%8+ '0');
        v/=8;
    }

    std::reverse(s.begin(), s.end());
    x = s;
}


//FIRST PART: WE ONLY CAN PRESS 3 BUTTONS AT A TIME
void compute_numbers(std::vector<std::string>& ops, int rec, int v, std::unordered_set<int>& set){

    if(rec == 0){ //3 buttons have already been pressed
        set.insert(v);
        return;
    }

    for(int i=0; i<ops.size(); i++){

        std::string x = std::to_string(v); //get the input number

        if(ops[i].length() == 1){// APPEND
            if(x.length()==1 && x[0] == '0') //replace '0' with the considered number
                x = ops[i];
            else
                x.push_back(ops[i][0]); //append the digit
        }
        else if(ops[i].length() == 2){ //MULTIPLICATION OR DIVISION
            if(ops[i][0] == '*')
                x = std::to_string(atoi(x.c_str()) * atoi(ops[i].substr(1).c_str()));
            else
                x = std::to_string(atoi(x.c_str()) / atoi(ops[i].substr(1).c_str()));
        }
        else if(ops[i].length() == 3){//CONVERSION IN BASE 8
            convert_to_octal(x);
        }
        else if(ops[i].length() == 4){// REPLACE DIGITS OR BKSP (REMOVE LAST DIGIT)
            if(ops[i][1]=='-'){//A->B
                for(int j = 0; j<x.size(); j++){
                    if(x[j]==ops[i][0])
                        x[j]=ops[i][3];
                }
            }
            else{//bksp
                if(x.length() > 0)
                    x.pop_back();
                else
                    x = "0";
            }

        }

        compute_numbers(ops, rec-1, atoi(x.c_str()), set);
    }
}



//WE CAN PRESS ANY BUTTON AS MANY TIMES WE WANT
//NUMBERS CANNOT HAVE MORE THAN 4 DIGITS: IGNORE OPERATIONS 
void compute_numbers_2(std::vector<std::string>& ops, int v, std::unordered_set<int>& set){

    for(int i=0; i<ops.size(); i++){

        set.insert(v); //to check if an iteration on v has already been performed in past iterations

        std::string x = std::to_string(v);
        
        if(ops[i].length() == 1){// APPEND
            if(x.length()==1 && x[0] == '0')
                x = ops[i];
            else{//check the limit on the digits
                if(x.size() == 4)//limit reached: just ignore the operation
                    continue;
                x.push_back(ops[i][0]);
            }
        }
        else if(ops[i].length() == 2){ //MULTIPLICATION OR DIVISION
            if(ops[i][0] == '*'){
                x = std::to_string(atoi(x.c_str()) * atoi(ops[i].substr(1).c_str()));
                if(x.size()>4)
                    continue;
            }
            else //by dividing we cannot exceed the maximum number of digits
                x = std::to_string(atoi(x.c_str()) / atoi(ops[i].substr(1).c_str()));
        }
        else if(ops[i].length() == 3){//CONVERSION IN BASE 8
            convert_to_octal(x);
            if(x.size()>4)
                continue;
        }
        else if(ops[i].length() == 4){// REPLACE DIGITS OR BKSP (REMOVE LAST DIGIT)
            if(ops[i][1]=='-'){//A->B: we cannot exceed the maximum number of digits
                for(int j = 0; j<x.size(); j++){
                    if(x[j]==ops[i][0])
                        x[j]=ops[i][3];
                }
            }
            else{//bksp:  we cannot exceed the maximum number of digits
                if(x.length() > 0)
                    x.pop_back();
                else
                    x = "0";
            }
        }

        int new_v = atoi(x.c_str());
        if(!set.contains(new_v)){
            compute_numbers_2(ops, new_v, set);
        }
    }
}


int main(int argc, char* argv[]){

    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }

    std::ifstream infile(argv[1]);
    std::string line;
    std::getline(infile, line);

    std::vector<std::string> ops;

    //parsing of the input string
    bool start = false;
    std::string s = "";
    for(int i = 0; i<line.size(); i++){
        if(line[i] == '['){
            start = true;
            s= "";
            continue;
        }
        if(line[i]==']'){
            start = false;
            ops.push_back(s);
            continue;
        }
        if(start){
            s.push_back(line[i]);
        }
    }
    ops.push_back(""); //we consider also the operation "do nothing"


    std::unordered_set<int> set; //will contain the resulting numbers without duplicates
    compute_numbers(ops, 3, 0, set);

    int sum = 0;
    for (auto iter = set.begin(); iter != set.end(); iter++){
        sum += *iter;
    }

    std::cout<<"sum "<<sum<<std::endl;



    //*********** SECOND PART OF THE PROBLEM **************/

    set.clear();

    compute_numbers_2(ops, 0, set);

    sum = 0;
    for (auto iter = set.begin(); iter != set.end(); iter++){
        sum += *iter;
    }

    std::cout<<"new sum "<<sum<<std::endl;


    return 0;
}