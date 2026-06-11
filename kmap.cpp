#include<iostream>
#include<vector>
#include<set>
#include<algorithm>
#include<string>

using namespace std;

int varCount;
int rows;
int cols;
int layers;
vector<int>gray={0,1,3,2}; //ordering for rows and columns in KMap

struct Cell{
    char value;
    int minterm;
};

vector<vector<vector<Cell>>>kmap;

// gives the corresponding minterm number from the KMap coordinates
int getMinterm(int layer,int row,int col){
    if(varCount==2) return (row<<1)|col;
    if(varCount==3) return (row<<2)|gray[col];
    if(varCount==4){
        int ab=gray[row];
        int cd=gray[col];
        return (ab<<2)|cd;
    }
    int bc=gray[row];
    int de=gray[col];
    return (layer<<4)|(bc<<2)|de;
}

//sets the dimensions of KMap based of varCount
void setDim(){
    if(varCount==2){
        rows=2;
        cols=2;
        layers=1;
    }
    else if(varCount==3){
        rows=2;
        cols=4;
        layers=1;
    }
    else if(varCount==4){
        rows=4;
        cols=4;
        layers=1;
    }
    else if(varCount==5){
        rows=4;
        cols=4;
        layers=2;
    }
    else{
        cout<<"Number of variables must be between 2 and 5\n";
        exit(0);
    }
}

//allocate the KMap structure
void createMap(){
    kmap.assign(layers,vector<vector<Cell>>(rows,vector<Cell>(cols)));
}

//reads KMap values from user input and fills the minterm numbers
void readMap(){
    if(varCount!=5){
        cout<<"KMap:\n";

        for(int r=0; r<rows; r++){
            for(int c=0; c<cols; c++){
                cin>>kmap[0][r][c].value;
                char ch=kmap[0][r][c].value;
                if(ch!= '0' && ch!='1' && ch!= 'x'){
                    cout<<"Invalid input\n";
                    exit(0);
                }

                kmap[0][r][c].minterm = getMinterm(0, r, c);
            }
        }
    }
    else{
        cout<<"KMap with A=0:\n";
        for(int r=0; r<4; r++){
            for(int c=0;c<4;c++){
                cin>>kmap[0][r][c].value;
                char ch = kmap[0][r][c].value;
                if(ch!='0' && ch!='1'&& ch!='x'){
                    cout<<"Invalid input\n";
                    exit(0);
                }
                kmap[0][r][c].minterm = getMinterm(0, r, c);
            }
        }
        cout<<"KMap with A=1:\n";

        for(int r=0; r<4; r++){
            for(int c=0; c<4; c++){
                cin>>kmap[1][r][c].value;
                char ch=kmap[1][r][c].value;
                if(ch!='0' && ch!='1' && ch!='x'){
                    cout<<"Invalid input\n";
                    exit(0);
                }

                kmap[1][r][c].minterm = getMinterm(1, r, c);
            }
        }
    }
}

//prints the KMap with minterm numbers and values for verification
void printMap(){
    if(varCount!=5){
        cout<<"Interpreted KMap:\n";
        for(int r=0; r<rows; r++){
            for(int c=0; c<cols; c++){
                cout<<kmap[0][r][c].minterm<<"("<<kmap[0][r][c].value<<") ";
            }
            cout<<"\n";
        }
    }
    else{
        cout<<"A=0\n";
        for(int r=0; r<4; r++){
            for(int c=0; c<4; c++){
                cout<<kmap[0][r][c].minterm<<"("<<kmap[0][r][c].value<<") ";
            }
            cout<<"\n";
        }
        cout<<"A=1\n";
        for(int r=0; r<4; r++){
            for(int c=0; c<4; c++){
                cout<<kmap[1][r][c].minterm<<"("<<kmap[1][r][c].value<<") ";
            }
            cout<<"\n";
        }
    }
}

struct Group{
    vector<int>cells;
    vector<int>covered;
    int size;
    string term;
};

vector<Group>groups;

//converts minterm number to binary
vector<int>getBits(int minterm){
    vector<int>bits(varCount);
    for(int i=0; i<varCount; i++){
        bits[i] = (minterm>>(varCount-1-i)) & 1;
    }
    return bits;
}

//builds the simplified SOP term for a group
string buildSOPTerm(const vector<int>& cells){
    if(cells.empty()) return "";

    vector<int>fixed(varCount,-1);

    vector<int>firstBits = getBits(cells[0]);

    for(int i=0; i<varCount; i++){
        fixed[i]=firstBits[i];
    }

    for(size_t k=1; k<cells.size(); k++){
        vector<int>bits = getBits(cells[k]);

        for(int i=0; i<varCount; i++){
            if(fixed[i]==2) continue;

            if(bits[i]!=fixed[i]) fixed[i]=2;
        }
    }
    string term;

    for(int i=0;i<varCount; i++){
        if(fixed[i]==2) continue;

        term += char('A'+i);

        if(fixed[i]==0) term+='\'';
    }
    if(term.empty()) return "1";
    return term;
}

//builds the simplified POS term for a group
string buildPOSTerm(const vector<int>& cells){
    if(cells.empty()) return "";
    vector<int>fixed(varCount,-1);
    vector<int>firstBits = getBits(cells[0]);

    for(int i=0; i<varCount; i++){
        fixed[i]=firstBits[i];
    }
    for(size_t k=1; k<cells.size(); k++){
        vector<int>bits=getBits(cells[k]);

        for(int i=0; i<varCount; i++){
            if(fixed[i]==2) continue;
            if(bits[i]!=fixed[i])fixed[i]=2;
        }
    }
    string term="(";
    bool first=true;

    for(int i=0; i<varCount; i++){
        if(fixed[i]==2) continue;
        if(!first) term+="+";

        first=false;
        term+=char('A'+i);

        if(fixed[i]==1) term+='\'';
    }

    if(first) return "0";
    term += ")";
    return term;
}

bool validSOPCell(char value){
    return value=='1' || value=='x';
}

bool isOne(char value){
    return value=='1';
}

bool validPOSCell(char value){
    return value == '0' || value=='x';
}

bool isZero(char value){
    return value=='0';
}

//generates a unique key for a group based on its cells to avoid duplicates
string groupKey(const vector<int>& cells){
    string key;
    for(int x : cells){
        key += to_string(x);
        key+=",";
    }
    return key;
}

//generates all valid SOP groups
void generateSOPGroups(){
    groups.clear();
    set<string>seen;
    vector<int>heights;
    vector<int>widths;
    for(int h=1; h<=rows; h*=2){
        heights.push_back(h);
    }
    for(int w=1; w<=cols; w*=2){
        widths.push_back(w);
    }
    int modes=1;
    if(varCount==5) modes=3;

    for(int lMode=0; lMode<modes; lMode++){
        for(int h : heights){
            for(int w : widths){
                int area=h*w;
                if((area & (area-1))!=0) continue;
                for(int sr=0; sr<rows; sr++){
                    for(int sc=0; sc<cols; sc++){
                        bool valid=true;
                        bool flagOne=false;

                        vector<int>cells;
                        vector<int>ones;

                        for(int dr=0; dr<h; dr++){
                            for(int dc=0; dc<w; dc++){
                                int r=(sr+dr)%rows;
                                int c=(sc+dc)%cols;

                                if(lMode==0){
                                    for(int layer=0; layer<layers; layer++){
                                        char value= kmap[layer][r][c].value;

                                        if(!validSOPCell(value)){
                                            valid=false;
                                            break;
                                        }
                                        int m=kmap[layer][r][c].minterm;
                                        cells.push_back(m);
                                        if(isOne(value)){
                                            flagOne=true;
                                            ones.push_back(m);
                                        }
                                    }
                                    if(!valid) break;
                                }
                                else if(lMode==1){
                                    char value = kmap[0][r][c].value;

                                    if(!validSOPCell(value)){
                                        valid=false;
                                        break;
                                    }

                                    int m = kmap[0][r][c].minterm;
                                    cells.push_back(m);
                                    if(isOne(value)){
                                        flagOne=true;
                                        ones.push_back(m);
                                    }
                                }
                                else{
                                    char value = kmap[1][r][c].value;
                                    if(!validSOPCell(value)){
                                        valid=false;
                                        break;
                                    }

                                    int m = kmap[1][r][c].minterm;
                                    cells.push_back(m);
                                    if(isOne(value)){
                                        flagOne=true;
                                        ones.push_back(m);
                                    }
                                }
                            }
                            if(!valid) break;
                        }
                        if(!valid) continue;
                        if(!flagOne) continue;
                        sort(cells.begin(), cells.end());
                        cells.erase(unique(cells.begin(),cells.end()),cells.end());
                        string key= groupKey(cells);
                        if(seen.count(key)) continue;
                        seen.insert(key);

                        Group g;
                        g.cells=cells;
                        g.covered=ones;
                        g.size=cells.size();
                        g.term=buildSOPTerm(cells);
                        groups.push_back(g);
                    }
                }
            }
        }
    }
}

//generates all valid POS groups
void generatePOSGroups(){
    groups.clear();
    set<string>seen;
    vector<int>heights;
    vector<int>widths;

    for(int h=1; h<=rows; h*=2){
        heights.push_back(h);
    }
    for(int w=1; w<=cols; w*=2){
        widths.push_back(w);
    }
    int modes=1;
    if(varCount==5) modes=3;

    for(int lMode=0; lMode<modes; lMode++){
        for(int h : heights){
            for(int w : widths){
                int area=h*w;
                if((area & (area-1))!=0) continue;

                for(int sr=0; sr<rows; sr++){
                    for(int sc=0; sc<cols; sc++){
                        bool valid=true;
                        bool flagZero=false;
                        vector<int>cells;
                        vector<int>zeros;
                        for(int dr=0; dr<h; dr++){
                            for(int dc=0; dc<w; dc++)
                            {
                                int r=(sr+dr)%rows;
                                int c=(sc+dc)%cols;
                                if(lMode==0)
                                {
                                    for(int layer=0; layer<layers; layer++)
                                    {
                                        char value= kmap[layer][r][c].value;
                                        if(!validPOSCell(value)){
                                            valid=false;
                                            break;
                                        }
                                        int m= kmap[layer][r][c].minterm;
                                        cells.push_back(m);

                                        if(isZero(value)){
                                            flagZero=true;
                                            zeros.push_back(m);
                                        }
                                    }

                                    if(!valid) break;
                                }
                                else if(lMode==1){
                                    char value=kmap[0][r][c].value;
                                    if(!validPOSCell(value)){
                                        valid=false;
                                        break;
                                    }
                                    int m=kmap[0][r][c].minterm;
                                    cells.push_back(m);
                                    if(isZero(value)){
                                        flagZero=true;
                                        zeros.push_back(m);
                                    }
                                }
                                else{
                                    char value=kmap[1][r][c].value;

                                    if(!validPOSCell(value)){
                                        valid=false;
                                        break;
                                    }

                                    int m=kmap[1][r][c].minterm;
                                    cells.push_back(m);
                                    if(isZero(value)){
                                        flagZero=true;
                                        zeros.push_back(m);
                                    }
                                }      
                            }
                            if(!valid) break;
                        }
                        if(!valid) continue;
                        if(!flagZero)continue;
                        sort(cells.begin(), cells.end());
                        cells.erase(unique(cells.begin(), cells.end()), cells.end());
                        string key= groupKey(cells);
                        if(seen.count(key)) continue;
                        seen.insert(key);

                        Group g;
                        g.cells=cells;
                        g.covered=zeros;
                        g.size=cells.size();
                        g.term=buildPOSTerm(cells);
                        groups.push_back(g);
                    }
                }
            }
        }
    }
}

//stores selected groups for SOP and POS
struct GroupSel{
    vector<int>covered;
    string term;
    int size;
};

vector<GroupSel>sopSelected;
vector<GroupSel>posSelected;

//greedily selects SOP groups that cover all 1s
void solveSOP(){
    sopSelected.clear();
    //collect all minterms that have 1
    set<int>allOnes;
    for(int layer=0; layer<layers; layer++){
        for(int r=0; r<rows; r++){
            for(int c=0; c<cols; c++){
                if(kmap[layer][r][c].value=='1'){
                    allOnes.insert(kmap[layer][r][c].minterm);
                }
            }
        }
    }
    vector<Group>candidates=groups;
    //prefer larger groups to cover more minterms and get simpler expressions
    sort(candidates.begin(),candidates.end(),[](const Group& a, const Group& b){return a.size>b.size;});
    set<int>covered;
    //keep selecting groups until all 1s are covered
    while(covered.size()<allOnes.size()){
        int best=-1;
        int bestGain=0;
        for(int i=0; i<(int)candidates.size(); i++){
            int gain=0;
            for(int m : candidates[i].covered){
                if(allOnes.count(m)&& !covered.count(m)) gain++;       
            }
            //if a group doesn't cover any new minterm, skip it. 
            //prefer the group covering the most new minterms, if tied, prefer the larger group
            if(gain==0) continue;
            if(best==-1 || gain>bestGain || (gain==bestGain && candidates[i].size>candidates[best].size)){
                bestGain=gain;
                best=i;
            }
        }

        if(best==-1) break;
        //select the best group and mark all its covered minterms
        GroupSel s;
        s.covered=candidates[best].covered;
        s.term= candidates[best].term;
        s.size= candidates[best].size;
        sopSelected.push_back(s);
        for(int m : candidates[best].covered){
            covered.insert(m);
        }
    }
}

//greedily selects POS groups that cover all 0s
void solvePOS(){
    posSelected.clear();
    //collect all minterms that have 0
    set<int>allZeros;
    for(int layer=0; layer<layers; layer++){
        for(int r=0; r<rows; r++){
            for(int c=0; c<cols; c++){
                if(kmap[layer][r][c].value=='0'){
                    allZeros.insert(kmap[layer][r][c].minterm);
                }
            }
        }
    }

    vector<Group>candidates=groups;
    //prefer larger groups to cover more minterms and get simpler expressions
    sort(candidates.begin(),candidates.end(),[](const Group& a, const Group& b){return a.size>b.size;});
    set<int>covered;
    //keep selecting groups until all 0s are covered
    while(covered.size()<allZeros.size()){
        int best=-1;
        int bestGain=0;
        for(int i=0; i<(int)candidates.size(); i++){
            int gain=0;
            for(int m : candidates[i].covered){
                if(allZeros.count(m) &&!covered.count(m)) gain++;
            }
            //if a group doesn't cover any new minterm, skip it. 
            //prefer the group covering the most new minterms, if tied, prefer the larger group
            if(gain==0) continue;
            if(best==-1 || gain>bestGain || (gain==bestGain && candidates[i].size>candidates[best].size)){
                bestGain=gain;
                best=i;
            }        
        }

        if(best==-1)break;
        //select the best group and mark all its covered minterms
        GroupSel s;
        s.covered=candidates[best].covered;
        s.term= candidates[best].term;
        s.size= candidates[best].size;
        posSelected.push_back(s);
        for(int m : candidates[best].covered){
            covered.insert(m);
        }
    }
}

//prints the final simplified SOP expression
void printSOP(){
    cout<<"SOP:\n";
    bool hasOne=false;
    for(int layer=0; layer<layers; layer++){
        for(int r=0; r<rows; r++){
            for(int c=0; c<cols; c++){
                if(kmap[layer][r][c].value=='1') hasOne=true;
            }
        }
    }

    if(!hasOne){
        cout<<"0\n";
        return;
    }

    for(size_t i=0; i<sopSelected.size(); i++){
        if(i) cout<<"+";
        cout<<sopSelected[i].term;
    }
    cout<<"\n";
}

//prints the final simplified POS expression
void printPOS(){
    cout<<"POS:\n";
    bool hasZero=false;
    for(int layer=0; layer<layers; layer++){
        for(int r=0; r<rows; r++){
            for(int c=0; c<cols; c++){
                if(kmap[layer][r][c].value=='0') hasZero=true;
            }
        }
    }

    if(!hasZero){
        cout<<"1\n";
        return;
    }

    for(size_t i=0; i<posSelected.size(); i++){
        cout<<posSelected[i].term;
    }
cout<<"\n";
}

//prints all generated groups for debugging
void printGroups(){
    cout<<"Generated Groups\n\n";
    for(const Group& g : groups){
        cout<<"Size "<<g.size<<" : "<<g.term<<"\n";
    }
}

//checks if group a is a subset of group b
bool isSubset(const vector<int>& a,const vector<int>& b){
    int i=0;
    int j=0;
    while(i<a.size()&&  j<b.size()){
        if(a[i]==b[j]){
            i++;
            j++;
        }
        else if(a[i]>b[j]) j++;
        else return false;
    
    }
    return i==a.size();
}

//removes the subset groups 
void removeSubGroups(){
    vector<Group>filtered;
    for(int i=0; i<groups.size(); i++){
        bool dominated=false;
        for(int j=0; j<groups.size(); j++){
            if(i==j) continue;
            if(groups[j].size<=groups[i].size) continue;
            if(isSubset(groups[i].covered,groups[j].covered)){
                dominated=true;
                break;
            }
        }
        if(!dominated) filtered.push_back(groups[i]);
    }
    groups=filtered;
}

int main()
{
    cout<<"Number of variables: ";
    cin>>varCount;
    setDim();
    createMap();
    readMap();
//  printMap();
    generateSOPGroups();
    removeSubGroups();
    solveSOP();
    printSOP();
    generatePOSGroups();
    removeSubGroups();
    solvePOS();
    printPOS();
    return 0;
}