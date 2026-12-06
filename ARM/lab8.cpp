int func(int a,int* b){
    if(a<3){
        return -1;
    }
    int ans=0;
    int i=0;
    for(;i<a;i++){
        int tmp=*(b+i);
        ans+=tmp;
    }
    return ans;
}


int func2(int a,int* b){
    if(a<=0 || a>=8)return -1;
    int ans=0;
    int i=0;
    for(;i<a;i++){
        unsigned char tmp=*(b+i);
        ans^=tmp;
    }
    return ans&0xFF;
}
struct A{
    int a;
    int b;
    int c;
    char d;
};
int func3(A &a){
    if(a.a!=1)return -1;
    char d=a.d;
    if(d&1==0){
        return a.b+a.c;
    }
}