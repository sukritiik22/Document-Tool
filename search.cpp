//2// Do NOT add any other includes
#include "search.h"

void lower(string &word){
    for (int i = 0; i < word.size(); i++){
        if (word[i] >= 'A' && word[i] <= 'Z'){
            word[i] = tolower(word[i]);
        }
    }
}

//int skipidx(int index,string &pattern,string &sen){
//    int n = pattern.size();
//    int m = sen.size();
//    if(n>m)
//        return -1;
//    if((index + n - 1) > m)
//        return -1;
//    while((pattern[n-1] == sen[index + n - 1]) && n != 0){
//        n--;
//    }
//    if(n==0){
//        return 0;
//    }
//    int r = index+n-1;
//    for(n;n>=0;n--){
//        if(pattern[n] == sen[r]){
//            return(r-index-n);
//        }
//    }
//    return(pattern.size());
//}
//int hashval2 = 60000;
//
//int hashfun(int code, int page, int paragraph, int sentence_no){
//    vector<int> v{11,13,17,19,23,29,31,37,43,47};
//    int s = 0;
//    s = code*v[code%10] + page*v[page%10] + paragraph*v[paragraph%10] + sentence_no*v[sentence_no%10];
//    return(s%hashval2);
//}
SearchEngine::SearchEngine(){
    S_table = {};
}

 SearchEngine::~SearchEngine(){
      for(int i=0;i<S_table.size();i++){
         delete(S_table[i]);
         S_table[i] = nullptr;
      }
 }
void prep(string& pat,vector<int>& arr) {
    arr[0] = 0;
    int len = 0;int k = 1;
    while (k < pat.size()) {
        if (pat[k] != pat[len]) {
            if (len != 0) {
                len = arr[len - 1];
            } else {
                arr[k] = 0;
                k++;
            }
        } else {
            len++;
            arr[k] = len;
            k++;
        }
    }
}
void SearchEngine::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence){
    lower(sentence);
    SNode* p = new SNode(book_code,page,paragraph,sentence_no,sentence);
    S_table.push_back(p);
    return;
}

Node* SearchEngine::search(string pattern, int& n_matches) {
    lower(pattern);
    vector<Node*> v;
    string pat = pattern;
    for (int tt = 0; tt < S_table.size(); tt++) {
        SNode *k = S_table[tt];
        int b_code = k->bookcode;
        int pg = k->pg;
        int para = k->para;
        int s_no = k->s_no;
        string txt = k->s;
        vector<int> arr;
        for(int g = 0;g<pat.size();g++){
            arr.push_back(NULL);
        }
        prep(pat, arr);
        int p1 = 0;int p2 = 0;
        while ((pat.size() - p2)<=(txt.size() - p1)) {
            if (pat[p2] == txt[p1]) {
                p2++;p1++;
            }
            else{
                if (p2 == pat.size()) {
                    Node* n = new Node(b_code,pg,para,s_no,(p1-p2));
                    n_matches++;
                    v.push_back(n);
                    p2 = arr[p2 - 1];
                } else if (p1 < txt.size() && pat[p2] != txt[p1]) {
                    if (p2 != 0) {
                        p2 = arr[p2 - 1];
                    } else {
                        p1++;
                    }
                }
            }
        }
    }
    for(int i=0;i<v.size();i++){
        if(i==0){
            if(v.size()==1){
                v[i]->left=nullptr;
                v[i]->right=nullptr;
            }else{
                v[i]->left = nullptr;
                v[i]->right = v[i + 1];
            }

        }
        else if(i==(v.size()-1)){
            v[i]->left = v[i-1];
            v[i]->right = nullptr;
        }
        else{
            v[i]->left = v[i-1];
            v[i]->right = v[i+1];
        }
    }
    if(v.size()==0){
        return nullptr;
    }
    return v[0];
}

//int main(){
//    cout << "hello madharchod" << endl;
//    SearchEngine se;
//    se.insert_sentence(1, 1, 1, 1, "Big buddy did me wrona=][3r1r-0]2';Dg but what.");
//    se.insert_sentence(1, 1, 1, 2, "didasfknafwldiddididqnv'p -0]2';Dg bdidufwefw031-02ml't whidds");
//    int nmat = 0;
//    Node *npt = se.search("did", nmat);
//    cout << nmat << endl;
//    while (npt)
//    {
//        std::cout << npt->sentence_no << " - " << npt->offset << std::endl;
//        npt = npt->right;
//    }
//}
