#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <unordered_map>
#include <queue>
#include <cmath>

struct Node{
    int id;
    std::vector<int> conn;
};


//compute the distances of all numbers from the source one
void compute_distances(std::unordered_map<int, std::vector<int>> map, int source, std::unordered_map<int, int>& distances){

    std::queue<int> q;

    q.push(source); //id source node
    distances[source] = 0;

    while(!q.empty()){

        int v = q.front();
        q.pop();
        
        for(int u : map[v]){

            if(distances.count(u) ==0){// the element is not present
                distances[u] = distances[v] + 1;
                q.push(u);
            }       
        }
    }

    // std::cout<<"distances of "<<source<<" : "<<std::endl;
    // for(auto [value, distance] : distances){
    //     std::cout<<value<<"->"<<distance<<std::endl;
    // }

}

int main(int argc, char* argv[]){

    if(argc !=2){
        std::cout<<"main input_file"<<std::endl;
        return 0;
    }

    std::ifstream infile(argv[1]);
    std::string line;


    std::vector<Node> nodes;

    //PARSE THE INPUT
    while(std::getline(infile, line)){

        Node n;
        int i = 0; 

        std::string s = "";
        while(i<line.size() && line[i]!='-'){
            s.push_back(line[i]);
            i++;
        }
        n.id = atoi(s.c_str());

        ++i; //to move one more than '-'
        s = "";

        while(i<line.size()){
            if(line[i]!=',')
                s.push_back(line[i]);
            else{
                n.conn.push_back(atoi(s.c_str()));
                s = "";
            }
            i++;
        }
        if(s.length() > 0){
            n.conn.push_back(atoi(s.c_str()));
        }
        nodes.push_back(n);
    }

    //USE A MAP TO BE FASTER IN THE ACCESSES OF THE EDGES OF A NODE
    std::unordered_map<int, std::vector<int>> map;

    for(int i=0; i<nodes.size(); i++){
        map[nodes[i].id].insert(map[nodes[i].id].end(), nodes[i].conn.begin(), nodes[i].conn.end() );
        for(int j=0; j<nodes[i].conn.size(); j++){
            map[nodes[i].conn[j]].push_back(nodes[i].id);
        }
    }

    nodes.clear();

    
    std::queue<int> queue;
    std::unordered_map<int, int> level;

    for (auto [id, connections] : map) {
        level[id] = -1;

        if (connections.size() < 4) { // on the border of the square
            level[id] = 0;
            queue.push(id);
        }
    }

    int max_level = -1;
    int max_value = -1;
    while(!queue.empty()){

        int v = queue.front();
        queue.pop();

        if (level[v] > max_level) {
            max_level = level[v];
            max_value = v;
        }

        for (int u : map[v]) {
            if (level[u] == -1) {
                level[u] = level[v] + 1;
                queue.push(u);
            }
        }
    }
    
    std::cout<<"value in the middle "<<max_value<<std::endl;




    // ************* PART 2 ****************
    
    //corner of the matrixes: 
    std::vector<int> corner;

    for (auto [id, connections] : map) {
        if (connections.size() == 2) { // on the border of the square
            corner.push_back(id);
        }
    }

    int square_side = std::sqrt(map.size()); //ids are n x n

    int corner_top_left = -1;
    int corner_top_right = -1;

    std::unordered_map<int, int> d_top_left;
    std::unordered_map<int, int> d_top_right;


    //THIS IMPLICITELY HARDCODE THE GIVEN COORDINATES OF 1,2,3. IF DIFFERENT COORDINATES ARE ASSUMED THIS OBSERVATION CANNOT APPLY ANYMORE
    for(int i=0; i<corner.size(); i++){
        std::unordered_map<int, int> distances;
        compute_distances(map, corner[i], distances);

        if(distances[2] < distances[1] && distances[2] < distances[3]){
            corner_top_right = corner[i];
            d_top_right = distances;
        }
        else if(distances[1] < distances[2] && distances[1] < distances[3]){
            corner_top_left = corner[i];
            d_top_left = distances;
        }
    }


    int query_value = 2026;

    //we compute the offset on y thus the number associatedwith its row
    int one_y_offset = (d_top_right[1] + d_top_left[1] - square_side)/2; //1 is in the row number one_y_offset
    int query_y_offset = (d_top_right[query_value] + d_top_left[query_value] - square_side)/2; //1 is in the row number one_y_offset
    
    //now we compute the column number

    int one_x_offset = d_top_left[1] - one_y_offset; //1 is in the row number one_y_offset
    int query_x_offset = d_top_left[query_value] - query_y_offset; //1 is in the row number one_y_offset

    query_y_offset += 47 - one_y_offset; //row
    query_x_offset += 30 - one_x_offset; //column

    std::cout<<"coordinates of 2026 in the matrix "<<query_y_offset<<","<<query_x_offset<<std::endl;

    return 0;

}