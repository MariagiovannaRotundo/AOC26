#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <iterator>
#include <climits>
#include <queue>
#include <algorithm>
#include <cmath>




struct Elem{
    int t = -1;
    int l = -1;
    int r = -1;
    int b = -1;
};


void convert(Elem* e, char c){

    switch(c){

        case '#':
            *e = {0,0,0,0};
            break;
        case '|':
            *e = {1,0,0,1};
            break;
        case '-':
            *e = {0,1,1,0};
            break;
        case 'F':
            *e = {0,0,1,1};
            break;
        case '7':
            *e = {0,1,0,1};
            break;
        case 'L':
            *e = {1,0,1,0};
            break;
        case 'J':
            *e = {1,1,0,0};
            break;

    }

}

char get_char(Elem* e){

    if(e->t ==0 && e->l ==0 && e->r ==0 && e->b == 0)
        return '#';
    if(e->t ==1 && e->l ==0 && e->r ==0 && e->b == 1)
        return '|';
    if(e->t ==0 && e->l ==1 && e->r ==1 && e->b == 0)
        return '-';
    if(e->t ==0 && e->l ==0 && e->r ==1 && e->b == 1)
        return 'F';
    if(e->t ==0 && e->l ==1 && e->r ==0 && e->b == 1)
        return '7';
    if(e->t ==1 && e->l ==0 && e->r ==1 && e->b == 0)
        return 'L';
    if(e->t ==1 && e->l ==1 && e->r ==0 && e->b == 0)
        return 'J';
    
    return '.';

}

int get_cost(char c){

    if(c == '|')
        return 2;
    if(c == '-')
        return 3;
    if(c == 'F')
        return 5;
    if(c == '7')
        return 7;
    if(c == 'L')
        return 11;
    if(c == 'J')
        return 13;
    
    return 0;
}


bool check_validity(std::vector<std::vector<Elem>>& m, int j, int k, Elem* e){

    if(j==0 && e->l != 0) return false;
    if(k==0 && e->t != 0) return false;
    if(j==m.size()-1 && e->r != 0) return false;
    if(k==m[0].size()-1 && e->b != 0) return false;
     
    if(j>0 && m[j-1][k].r != -1 && e->l != m[j-1][k].r) return false;    
    if(k>0 && m[j][k-1].b != -1 && e->t != m[j][k-1].b == 1) return false;
    if(j<m.size()-1 && m[j+1][k].l != -1 && e->r != m[j+1][k].l == 1) return false;
    if(k<m[0].size()-1 &&  m[j][k+1].t != -1 && e->b != m[j][k+1].t == 1) return false;
    
    return true;

}

bool check_loops(std::vector<std::vector<Elem>>& m, int j, int k, int count_holes) {
    
    int width = m.size();
    int height = m[0].size();

    if (j < 0 || j >= width || k < 0 || k >= height)
        return false;

    int total = 1 * width * height - count_holes; ///num cells - nums of #

    // order: top, left, right, bottom.
    int dx[4] = {0, -1, 1, 0}; //how we move on x <- x ->
    int dy[4] = {-1, 0, 0, 1}; // how me move on y  
    int opposite[4] = {3, 2, 1, 0};

    int x = j, y = k;
    int previous_x = -1, previous_y = -1;

    for (long long length = 1; length <= total; ++length) {
        Elem current = m[x][y];
        char c = get_char(&current);

        if (c == '.') return true; // chain still open.
        if (c == '#') return false; 

        int sides[4] = {current.t, current.l, current.r, current.b};

        int direction = -1;

        // follow the trace without going on the previous cell
        for (int d = 0; d < 4; ++d) {
            if (sides[d] == 1 && (x + dx[d] != previous_x || y + dy[d] != previous_y)) {
                direction = d;
                break;
            }
        }

        if (direction == -1) return false;

        int next_x = x + dx[direction];
        int next_y = y + dy[direction];

        if (next_x < 0 || next_x >= width || next_y < 0 || next_y >= height)
            return false;

        const Elem next = m[next_x][next_y];
        const int next_sides[4] = {next.t, next.l, next.r, next.b};

        // if the neighbour have a 0 instead of a 1 (do not match the current symbol)
        if (next_sides[opposite[direction]] == 0)
            return false;

        if (next_x == j && next_y == k) //we saw the whole loop and we are back to the initial position
            return length == total; // have we seen the whole matrix (except the #)?

        previous_x = x; //continue to the next position of trace
        previous_y = y;
        x = next_x;
        y = next_y;
    }

    return false;
}


bool complete_matrix(std::queue<std::pair<int,int>> q, std::vector<std::vector<Elem>>& m, int count_holes){

    if(q.empty()){
        for(int w = 0; w<m.size(); w++)
            for(int h =0; h<m[0].size(); h++)
                if(get_char(&m[w][h]) != '#')
                    return check_loops(m, w, h, count_holes);
        return true;
    }

    std::vector<char> valid_char = {'|', '-', 'F', '7', 'L', 'J'};
      
    int count_valid = 0;
    int count_ones = 0;

    //ANALYSE THE OPTIONS FOR THE FIRST ELEMENT OF THE QUEUE
    int j =  q.front().first;
    int k =  q.front().second;
    q.pop();

    //count the 0s in the neighbours
    if(j>0){//left exists
        count_valid += (m[j-1][k].r == 1 || m[j-1][k].r == -1);
        count_ones += m[j-1][k].r == 1;
    }
    if(k>0){//top exists
        count_valid += (m[j][k-1].b == 1 || m[j][k-1].b == -1);
        count_ones += m[j][k-1].b == 1;
    }
    if(j<m.size()-1){//right exists
        count_valid += (m[j+1][k].l == 1 || m[j+1][k].l == -1);
        count_ones += m[j+1][k].l == 1;
    }
    if(k<m[0].size()-1){//top exists
        count_valid += (m[j][k+1].t == 1 || m[j][k+1].t == -1);
        count_ones += m[j][k+1].t == 1;
    }

    if(count_ones == 2){

        m[j][k] = {0,0,0,0};

        if(j>0)//left exists
            m[j][k].l = m[j-1][k].r == 1;
        if(k>0)//top exists
            m[j][k].t = m[j][k-1].b == 1;
        if(j<m.size()-1)//right exists
            m[j][k].r = m[j+1][k].l == 1;
        if(k<m[0].size()-1)//top exists
            m[j][k].b = m[j][k+1].t == 1;

        if(check_loops(m, j, k, count_holes)){
            bool valid = complete_matrix(q, m, count_holes);
            if(!valid)
                m[j][k] = {-1,-1,-1,-1};
            return valid;
        }
        else{
            m[j][k] = {-1,-1,-1,-1};
            return false;
        }
    }
    else if(count_valid == 2){

        m[j][k] = {0,0,0,0};

        if(j>0)//left exists
            m[j][k].l = m[j-1][k].r != 0; 
        if(k>0)//top exists
            m[j][k].t = m[j][k-1].b != 0; 
        if(j<m.size()-1)//right exists
            m[j][k].r = m[j+1][k].l != 0; 
        if(k<m[0].size()-1)//top exists
            m[j][k].b = m[j][k+1].t != 0; 

        if(check_loops(m, j, k, count_holes)){
            bool valid = complete_matrix(q, m, count_holes);
            if(!valid)
                m[j][k] = {-1,-1,-1,-1};
            return valid;
        }
        else{
            m[j][k] = {-1,-1,-1,-1};
            return false;
        }
    }
    else{
        Elem e;
        for(char c: valid_char){

            convert(&e, c);
            if(!check_validity(m, j, k, &e))
                continue;
            else{//curr char is valid

                //try to change the matrix with it
                m[j][k] = e;

                if(check_loops(m, j, k, count_holes)){ //check for the loops
                    bool valid = complete_matrix(q, m, count_holes);
                    if(!valid){
                        m[j][k] = {-1,-1,-1,-1};
                        continue;
                    }
                    return true;
                }
                else{
                    m[j][k] = {-1,-1,-1,-1};
                    continue;
                }
            }
        }
        return false;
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
    if(!line.empty() && line[line.size()-1] == '\r')
            line.pop_back();

    std::vector<std::vector<Elem>> m(line.size());

    std::queue<std::pair<int,int>> q;

    std::cout<<"READ THE LINES "<<m.size()<<std::endl;

    int count_holes = 0;

    do{
        if(!line.empty() && line[line.size()-1] == '\r')
            line.pop_back();

        for(int i=0; i<line.size(); i++){
            Elem e;
            if(line[i]=='#')
                count_holes++;
            if(line[i]!='.')
                convert(&e, line[i]);
            else
                q.push({i, m[i].size()}); //positions in m of the element
            m[i].push_back(e);
        }
    }while(std::getline(infile, line));


    bool found = true;
    int count_valid = 0;
    int count_ones = 0;

    while(found){

        found = false;
        int i = q.size();

        while(i>0){

            int j =  q.front().first;
            int k =  q.front().second;
            q.pop();

            //manage corners != #
            if(j ==0 && k ==0){
                convert(&m[j][k], 'F');
                found = true;
                i--;
                continue;
            }
            if(j == m.size()-1 && k ==0){
                convert(&m[j][k], '7');
                found = true;
                i--;
                continue;
            }
            if(j ==0 && k ==m[0].size()-1){
                convert(&m[j][k], 'L');
                found = true;
                i--;
                continue;
            }
            if(j == m.size()-1 && k == m[0].size()-1){
                convert(&m[j][k], 'J');
                found = true;
                i--;
                continue;
            }

            count_valid = 0;
            count_ones = 0;

            //count the 0s in the neighbours
            if(j>0){//left exists
                count_valid += (m[j-1][k].r == 1 || m[j-1][k].r == -1);
                count_ones += m[j-1][k].r == 1;
            }
            if(k>0){//top exists
                count_valid += (m[j][k-1].b == 1 || m[j][k-1].b == -1);
                count_ones += m[j][k-1].b == 1;
            }
            if(j<m.size()-1){//right exists
                count_valid += (m[j+1][k].l == 1 || m[j+1][k].l == -1);
                count_ones += m[j+1][k].l == 1;
            }
            if(k<m[0].size()-1){//top exists
                count_valid += (m[j][k+1].t == 1 || m[j][k+1].t == -1);
                count_ones += m[j][k+1].t == 1;
            }

            if(count_ones == 2){
                found = true;

                m[j][k] = {0,0,0,0};

                if(j>0)//left exists
                    m[j][k].l = m[j-1][k].r == 1;
                if(k>0)//top exists
                    m[j][k].t = m[j][k-1].b == 1;
                if(j<m.size()-1)//right exists
                    m[j][k].r = m[j+1][k].l == 1;
                if(k<m[0].size()-1)//top exists
                    m[j][k].b = m[j][k+1].t == 1;
            }
            else 
            if(count_valid == 2){
                found = true;

                m[j][k] = {0,0,0,0};

                if(j>0)//left exists
                    m[j][k].l = (m[j-1][k].r == 1 || m[j-1][k].r == -1);
                if(k>0)//top exists
                    m[j][k].t = (m[j][k-1].b == 1 || m[j][k-1].b == -1);
                if(j<m.size()-1)//right exists
                    m[j][k].r = (m[j+1][k].l == 1 || m[j+1][k].l == -1);
                if(k<m[0].size()-1)//top exists
                    m[j][k].b = (m[j][k+1].t == 1 || m[j][k+1].t == -1);
            }
            else{
                q.push({j,k}); //to analyze again in the following steps
            }

            i--;
        }

    }

    // std::cout<<"matrix "<<std::endl;
    // for(int i=0; i<m[0].size(); i++){
    //     for(int j=0; j<m.size();j++){
    //         std::cout<<get_char(&m[j][i])<<" ";
    //     }
    //     std::cout<<std::endl;
    // }


    //compute the cost of printing
    long long int cost = 0;

    // std::cout<<"matrix "<<std::endl;
    for(int i=0; i<m.size(); i++){
        for(int j=0; j<m[0].size();j++){
            char c = get_char(&m[i][j]);
            if(c!='.'){
                cost += (1 + j + i *1000)*get_cost(c);
            }
        }
    }

    std::cout<<"cost "<<cost<<std::endl;


    // ******** PART 2 *********

    //recursive
    bool res = complete_matrix(q, m, count_holes);

    if(!res){
        std::cerr<<"ERROR IN THE COMPLETION OF THE MATRIX "<<std::endl;
        exit(-1);
    }

    cost = 0;
    for(int i=0; i<m.size(); i++){
        for(int j=0; j<m[0].size();j++){
            char c = get_char(&m[i][j]);
            cost += (1 + j + i *1000)*get_cost(c);
        }
    }

    std::cout<<"new cost "<<cost<<std::endl;


    return 0;

}
