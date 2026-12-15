/*
* Matrices
* Complexity: O(n) build, O(1) query
* Verified: -
*/

// Multiplies N by M matrices and M by 
vector<vector<ll>> mul(vector<vector<ll>>& a, vector<vector<ll>>& b) {
    vector<vector<ll>> c(n+1, vector<ll>(n+1,0));
    for(int i=0;i<n+1;i++){
        for(int k=0;k<n+1;k++){
            for(int j=0;j<n+1;j++){
                c[i][j]+=(a[i][k]*b[k][j])%MOD;
                c[i][j]%=MOD;
            }
        }
    }
    return c;
}

vector<vector<ll>> mdpow(vector<vector<ll>>& a, int p) {
    if(p==0){
        vector<vector<ll>> c(n+1, vector<ll>(n+1,0));
        for(int i=0;i<=n;i++){c[i][i]=1;}
        return c;
    }
    if(p==1){return a;}
    vector<vector<ll>> hf=mdpow(a,p/2);
    vector<vector<ll>> ret=mul(hf,hf);
    if(p%2==0){return ret;}
    else{return mul(ret,a);}
}

