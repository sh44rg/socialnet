#include <iostream>
#include <unordered_map>
#include <map>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <unordered_set>
#include <queue>


class Post{
    public:
    std::string content;
    int postindex;
};


class Node{
    public:
    Post post;
    Node* parent;
    Node* lc;
    Node* rc;
    int height;
    int size;
    Node(Post p) : post(p), parent(nullptr), lc(nullptr), rc(nullptr), height(0) {}
};


class AVLTree {
private:

    int getHeight(Node* node) {
        if(node) return node->height;
        else return -1;
    }

    void updateHeight(Node* node) {
        if (node) {
            node->height = 1 + std::max(getHeight(node->lc), getHeight(node->rc));
        }
    }

    int getBalance(Node* node) {
        return node ? (getHeight(node->lc) - getHeight(node->rc)) : 0;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->lc;
        Node* subtree2 = x->rc;
        x->rc = y;
        y->lc = subtree2;
        x->parent = y->parent;
        y->parent = x;
        if (subtree2) {
            subtree2->parent = y;
        }
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->rc;
        Node* subtree2 = y->lc;
        y->lc = x;
        x->rc = subtree2;
        y->parent = x->parent;
        x->parent = y;
        if (subtree2) {
            subtree2->parent = x;
        }
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* rebalance(Node* node) {
        updateHeight(node);
        int balance = getBalance(node);
        if (balance > 1 and getBalance(node->lc) >= 0) {
            return rightRotate(node);
        }
        if (balance > 1 and getBalance(node->lc) < 0) {
            node->lc = leftRotate(node->lc);
            return rightRotate(node);
        }
        if (balance < -1 and getBalance(node->rc) <= 0) {
            return leftRotate(node);
        }
        if (balance < -1 and getBalance(node->rc) > 0) {
            node->rc = rightRotate(node->rc);
            return leftRotate(node);
        }
        return node;
    }

    Node* insertHelper(Node* node, Node* newNode, Node* parent) {
        if (!node) {
            newNode->parent = parent;
            return newNode;
        }

        int newKey = newNode->post.postindex;
        int nodeKey = node->post.postindex;

        if (newKey < nodeKey) {
            node->lc = insertHelper(node->lc, newNode, node);
        } else if (newKey > nodeKey) {
            node->rc = insertHelper(node->rc, newNode, node);
        } else {
            delete newNode;
            throw std::runtime_error("Duplicate postindex not allowed.");
        }
        return rebalance(node);
    }

    Node* findMin(Node* node) {
        if (!node) return nullptr;
        while (node->lc) {
            node = node->lc;
        }
        return node;
    }

    Node* findMax(Node* node) {
        if (!node) return nullptr;
        while (node->rc) {
            node = node->rc;
        }
        return node;
    }

    Node* removeHelper(Node* node, int key) {
        if (!node) {
            return nullptr;
        }
        if (key < node->post.postindex) {
            node->lc = removeHelper(node->lc, key);
        } else if (key > node->post.postindex) {
            node->rc = removeHelper(node->rc, key);
        } else {
            if (!node->lc || !node->rc) {
                Node* temp = node->lc ? node->lc : node->rc;
                if (temp) {
                    temp->parent = node->parent;
                }
                delete node;
                return temp;
            }
            Node* successor = findMin(node->rc);
            node->post = successor->post;
            node->rc = removeHelper(node->rc, successor->post.postindex);
        }
        return rebalance(node);
    }

    Node* searchHelper(Node* node, int key) {
        if (not node or node->post.postindex == key) {
            return node;
        }
        if (key < node->post.postindex) {
            return searchHelper(node->lc, key);
        }
        return searchHelper(node->rc, key);
    }

    void clear(Node* node) {
        if (node) {
            clear(node->lc);
            clear(node->rc);
            delete node;
        }
    }

public:
    Node* root;
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        clear(root);
    }

    void insert(Post p) {
        Node* newNode = new Node(p);
        root = insertHelper(root, newNode, nullptr);
    }

    void remove(int postIndex) {
        root = removeHelper(root, postIndex);
    }

    Node* max() {
        return findMax(root);
    }

    Node* min() {
        return findMin(root);
    }

    Node* predecessor(int postIndex) {
        Node* node = searchHelper(root, postIndex);
        if (!node) {
            return nullptr;
        }
        if (node->lc) {
            return findMax(node->lc);
        }
        Node* p = node->parent;
        while (p and node == p->lc) {
            node = p;
            p = p->parent;
        }
        return p;
    }

    std::vector<std::string> io_traversal(Node* node){
        std::vector<std::string> out;
        if(node!=nullptr){
            std::vector<std::string> left;
            std::vector<std::string> right;
            left = io_traversal(node->lc);
            right = io_traversal(node->rc);
            out.insert(out.end(), left.begin(), left.end());
            out.push_back(node->post.content);
            out.insert(out.end(), right.begin(), right.end());
        }
        return out;
    }
};




class User{
    public:
    int index;
    AVLTree posts;
    std::string username;
    int nposts=0;
    User(std::string username, int index){
        this->index = index;
        this->username = username;
    }
};


class Graph{
    std::unordered_map<std::string, int>  um;
    int nodes;
    std::vector<User*> vertices;
    std::vector<std::vector<int>> adjList;
    public:
    void insert(std::string username){
        vertices.push_back(new User(username, nodes));
        std::vector<int> adjnew;
        adjList.push_back(adjnew);
        um[username]=nodes;
        nodes++;
    }
    void addedge(std::string user1, std::string user2){
        int n1, n2;
        n1 = um[user1];
        n2 = um[user2];
        adjList[n1].push_back(n2);
        adjList[n2].push_back(n1);
    }
    std::vector<std::string> list_friends(std::string username){
        int n = um[username];
        std::vector<std::string> friends;
        for(int i=0;i<adjList[n].size();i++){
            std::string name;
            name = vertices[adjList[n][i]]->username;
            friends.push_back(name);
        }
        return friends;
    } 
    std::vector<std::string> suggest_friends(std::string username, int n){
        int n1= um[username];
        std::vector<std::pair<std::string, int>> sof;
        std::unordered_set<int> s;
        std::unordered_map<int, int> fa;
        s.insert(n1);
        for(int i=0;i<adjList[n1].size();i++){
            s.insert(adjList[n1][i]);
        }
        for(int i=0;i<adjList[n1].size();i++){
            for(int j=0;j<adjList[adjList[n1][i]].size();j++){
                if(s.count(adjList[adjList[n1][i]][j])==0){
                    fa[adjList[adjList[n1][i]][j]]=1;
                }
                else{
                    fa[adjList[adjList[n1][i]][j]]++;
                }
            }
        }
        std::vector<std::pair<int, std::string>> final;
        for(const auto& pair: fa){
            if(s.count(pair.first)==0){
                final.push_back(std::make_pair(pair.second, vertices[pair.first]->username));
            }
        }
        std::sort(final.begin(), final.end());
        std::reverse(final.begin(), final.end());
        std::vector<std::string> out;
        int m = std::min(n, (int)final.size());
        for(int i=0;i<m;i++){
            out.push_back(final[i].second);
        }
        return out;
    }
    int degofsep(std::string user1, std::string user2){
        std::unordered_map<int, int> hmp;
        int n1 = um[user1], n2 = um[user2];
        std::queue<int> bfs;
        bfs.push(n1);
        hmp[n1]=0;
        int cur;
        cur = bfs.front();
        while(cur!=n2 and not bfs.empty()){
            for(int i=0;i<adjList[cur].size();i++){
                if(hmp.count(adjList[cur][i])==0){
                    hmp[adjList[cur][i]]=hmp[cur]+1;
                    bfs.push(adjList[cur][i]);
                }
            }
            bfs.pop();
            cur = bfs.front();
        }
        if(hmp.count(n2)==0){
            return -1;
        }
        else{
            return hmp[n2];
        }
    }
    void addpost(std::string username, std::string post){
        int n = um[username];
        User* user = vertices[n];
        user->posts.insert(Post{post, user->nposts});
        user->nposts++;
    }
    std::vector<std::string> output_posts(std::string username, int n){
        int n1 = um[username];
        User* user = vertices[n1];
        std::vector<std::string> out;
        if(user->nposts<n){
            out = user->posts.io_traversal(user->posts.root);
            std::reverse(out.begin(), out.end());
        }
        else{
            out.push_back(user->posts.max()->post.content);
            for(int i=1;i<n;i++){
                out.push_back(user->posts.predecessor(user->nposts-i)->post.content);
            }
        }
        return out;
    }
    Graph(){
        nodes = 0;
    }
};


void to_lower(std::string& str){
    std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c){return std::tolower(c);});
    return;
}

int main(){
    Graph g;
    std::string inp;
    getline(std::cin, inp);
    while(inp!="EXIT"){
        std::stringstream inps(inp);
        std::string command;
        inps >> command;
        if(command=="ADD_USER"){
            std::string username;
            inps >> username;
            to_lower(username);
            g.insert(username);
            std::cout << "Added " << username << "!" << std::endl;
        }
        else if(command=="ADD_FRIEND"){
            std::string user1, user2;
            inps >> user1 >> user2;
            to_lower(user1);
            to_lower(user2);
            std::transform(user2.begin(), user2.end(), user2.begin(), [](unsigned char c){return std::tolower(c);});
            g.addedge(user1, user2);
            std::cout << user1 << " and " << user2 << " are now friends!" << std::endl;
        }
        else if(command=="LIST_FRIENDS"){
            std::string username;
            inps >> username;
            to_lower(username);
            std::vector<std::string> fr;
            fr = g.list_friends(username);
            std::sort(fr.begin(), fr.end());
            std::cout << username << "'s friends are: ";
            for(int i=0;i<fr.size();i++){
                std::cout << fr[i] << ' ';
            }
            std::cout << std::endl;
        }
        else if(command=="SUGGEST_FRIENDS"){
            std::string username;
            int n;
            inps >> username >> n;
            to_lower(username);
            std::vector<std::string> sugg = g.suggest_friends(username, n);
            std::sort(sugg.begin(), sugg.end());
            std::cout << "Friend suggestions: ";
            for(int i=0;i<sugg.size();i++){
                std::cout << sugg[i] << ' ';
            }
            std::cout << std::endl;
        }
        else if(command=="DEGREES_OF_SEPARATION"){
            std::string user1, user2;
            inps >> user1 >> user2;
            to_lower(user1);
            to_lower(user2);
            std::cout << "Degrees of separation: " << g.degofsep(user1, user2) << std::endl;
        }
        else if(command=="ADD_POST"){
            std::string user, post;
            inps >> user;
            getline(inps, post);
            post = post.substr(2, post.size()-3);
            to_lower(user);
            to_lower(post);
            g.addpost(user, post);
            std::cout << "Added post!" << std::endl;
        }
        else if(command=="OUTPUT_POSTS"){
            std::string user;
            int n;
            inps >> user >> n;
            to_lower(user);
            std::cout << "Posts of user " << user << ":" << std::endl;
            std::vector<std::string> posts = g.output_posts(user, n);
            for(int i=0;i<posts.size();i++){
                std::cout << posts[i] << std::endl;
            }
        }
        else{
            std::cout << "Invalid operation. List of valid operations:\n"
            "ADD_USER <username>\n"
            "ADD_FRIEND <username1> <username2>\n"
            "LIST_FRIENDS <username>\n"
            "SUGGEST_FRIENDS <username> <N>\n"
            "DEGREE_OF_SEPARATION <username1> <username2>\n"
            "ADD_POST <username> \"<post_content>\"\n"
            "OUTPUT_POSTS <username> <N>\n";
        }
        getline(std::cin, inp);
    }
    std::cout << "Exiting!" << std::endl;
    return 0;
}