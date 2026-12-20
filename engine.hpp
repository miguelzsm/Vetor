#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

namespace aim {
constexpr double RAD=3.14159265358979323846/180., YAW=.07, FOV=103., LIMIT=2.2;
constexpr int PER=12, BASE=8, TRAIN=2, FIRST=10, MID=16, LAST=22, TOTAL=30, MAX_BLOCKS=46;
constexpr int MIN_S=10, MAX_S=5000;
int rounded(double x){return clamp(int(lround(x)),MIN_S,MAX_S);}
// Empty = automatic, -1 = invalid. Keep thousandths exact in the UI and on disk.
int parseSensitivity(const wstring &input){
    if(input.empty())return 0;
    int number=0,places=0;
    bool separator=false;
    for(wchar_t c:input){
        if((c==L'.'||c==L',')&&!separator){separator=true;continue;}
        if(c<L'0'||c>L'9'||(separator&&++places>3))return -1;
        number=10*number+(c-L'0');
        if(number>MAX_S)return -1;
    }
    if(separator&&!places)return -1;
    while(places++<3)number*=10;
    return number>=MIN_S&&number<=MAX_S?number:-1;
}
double median(vector<double> v){
    if(v.empty())return 0;
    sort(v.begin(),v.end());
    return (v[v.size()/2]+v[(v.size()-1)/2])*.5;
}
double mean(const vector<double>&v){return v.empty()?0:accumulate(v.begin(),v.end(),0.)/v.size();}
struct Vec {
    double x,y,z;
    Vec operator*(double k)const{return {x*k,y*k,z*k};}
    Vec operator+(Vec b)const{return {x+b.x,y+b.y,z+b.z};}
    double dot(Vec b)const{return x*b.x+y*b.y+z*b.z;}
};
struct Camera{
    double yaw=0,pitch=0;
    Vec f{0,0,1},right{1,0,0},down{0,1,0};
    void set(double a,double b){
        yaw=remainder(a,360.); pitch=clamp(b,-88.,88.);
        double s=sin(yaw*RAD),c=cos(yaw*RAD),v=sin(pitch*RAD),w=cos(pitch*RAD);
        f={s*w,v,c*w}; right={c,0,-s}; down={-s*v,w,-c*v};
    }
    void move(int dx,int dy,int sens){set(yaw+dx*YAW*sens*.001,pitch+dy*YAW*sens*.001);}
    Vec local(double x,double y)const{
        return f*(cos(x*RAD)*cos(y*RAD))+right*(sin(x*RAD)*cos(y*RAD))+down*sin(y*RAD);
    }
    Vec view(Vec p)const{return {right.dot(p),down.dot(p),f.dot(p)};}
    double error(Vec p)const{return acos(clamp(p.dot(f),-1.,1.))/RAD;}
};
struct Trial {
    int type=0;
    double x=0,y=0,r=.6,speed=0;
    double displacement(double t)const{
        return speed*.48*sin(max(0.,t-.09)/.48);
    }
    Vec position(const Camera &start,double t)const{return start.local(x+displacement(t),y);}
};
struct Shot {
    int type=0,ms=0;
    double error=0,radius=1;
    bool hit()const{return ms>=100 && ms<2200 && error<=radius;}
    double score()const{
        if(ms<100||ms>=2200)return 0;
        double d=error/radius;
        return 100*(.62*hit()+.38*exp(-.65*d*d))*exp(-max(0,ms-180)/950.);
    }
};
struct Stats {
    int count=0,hits=0;
    vector<double> scores,times,errors;
    void add(Shot s){
        ++count; hits+=s.hit(); scores.push_back(s.score());
        if(s.hit())times.push_back(s.ms);
        errors.push_back(s.error);
    }
    double rate()const{return 100.*hits/max(1,count);}
    double value()const{return mean(scores);}
    double ms()const{return median(times);}
};
struct Block {
    int sens=0,pattern=0;
    vector<Shot> shots;
    double value()const{
        Stats st;for(auto &s:shots)st.add(s);return st.value();
    }
};
struct Report {
    int best=0,other=0,wins=0,pairs=0;
    double gap=0,uncertainty=0;
    bool reliable=false,boundary=false,usable=false;
    Stats a,b,detail[3];
};
#include "optimizer.hpp"

struct Session {
    uint32_t seed=0;
    int baseline=0;
    bool quick=false,classic=false;
    int aspect=0;
    int first()const{return quick?3:FIRST;}
    int last()const{return quick?6:LAST;}
    int total()const{return quick?10:TOTAL;}
    int maximum()const{return total()+16;}
    vector<double> reaches;
    vector<Block> plan;
    int done=0;
    // Unassisted horizontal movements give a starting scale, never a score.
    double reachAngle(int i)const{
        constexpr double sequence[8]={17,-26,11,-17,30,-11,26,-30};
        return sequence[i]*((seed&1)?1:-1);
    }
    bool acceptReach(double dx,double dy){
        if(dx==0||!isfinite(dx)||!isfinite(dy)||reaches.size()>=BASE)return false;
        double x=reachAngle((int)reaches.size());
        if(x*dx<=0 || abs(dx)<24 || abs(dy)>abs(dx)*.85 || abs(dx)>70000)return false;
        reaches.push_back(1000.*abs(x)/(YAW*max(24.,abs(dx))));
        if(reaches.size()==BASE)coarse();
        return true;
    }
    vector<Trial> trials(int i)const{
        // Paired trials use the same difficulties but shuffled order and mirrored directions.
        int p=plan.at(i).pattern;
        mt19937 common(seed+uint32_t(p)*7919u),order(seed+uint32_t(i)*9227u);
        auto u=[&](){return double(common()%1001)*.001;};
        vector<Trial> v;
        for(int k=0;k<3;++k){
            for(int j=0;j<2;++j){
                double x,y,r,sp=0;
                if(k==0){x=2.4+3.1*j+1.6*u();y=.45+1.2*u();r=.46+.11*j;}
                else if(k==1){x=13.+11.*j+5.*u();y=1.1+3.8*u();r=.69+.13*j;}
                else{x=7.5+5.*j+3*u();y=.5+1.8*u();r=.75+.09*j;sp=(8.+4.*j+2*u())*((p+j)%2?1:-1);}
                if(common()%2)y=-y;
                v.push_back({k,x,y,r,sp});v.push_back({k,-x,-y,r,-sp});
            }
        }
        // Constrain the running sum to avoid drift across the mouse pad.
        for(int attempt=0;attempt<500;++attempt){
            shuffle(v.begin(),v.end(),order);
            double a=0,b=0;bool ok=true;
            for(auto &t:v){a+=t.x;b+=t.y;if(abs(a)>34||abs(b)>8){ok=false;break;}}
            if(ok)break;
        }
        int side=(order()%2)?1:-1;
        v.insert(v.begin(),{{1,12.*side,-1.,1.05,0},{0,-12.*side,1.,.83,0}});
        return v;
    }
    Stats measure(int s,int begin,int end,int type=-1)const{
        Stats st;
        for(int i=begin;i<min(done,end);++i)if(plan[i].sens==s)
            for(auto z:plan[i].shots)if(type<0||type==z.type)st.add(z);
        return st;
    }
    vector<int> ranking(int lo,int hi)const{
        vector<int> a;
        for(int i=lo;i<hi;++i)if(find(a.begin(),a.end(),plan[i].sens)==a.end())a.push_back(plan[i].sens);
        stable_sort(a.begin(),a.end(),[&](int x,int y){return measure(x,lo,hi).value()>measure(y,lo,hi).value();});
        return a;
    }
    void mirrored(vector<int> choices,int p){
        mt19937 rng(seed+12347u*p);
        shuffle(choices.begin(),choices.end(),rng);
        for(int s:choices)plan.push_back({s,p,{}});
        if(quick)return;
        reverse(choices.begin(),choices.end());
        for(int s:choices)plan.push_back({s,p+1,{}});
    }
    void coarse(){
        if(quick){
            int a=baseline?baseline:rounded(clamp(median(reaches),25.,2200.));
            double multiplier=baseline?1.26:1.55;
            vector<int> v{a};
            for(int j=1;v.size()<3;j++)for(int dir:{-1,1}){
                int b=rounded(a*pow(multiplier,j*dir));
                if(v.size()<3&&find(v.begin(),v.end(),b)==v.end())v.push_back(b);
            }
            mirrored(v,1);return;
        }
        if(baseline){
            // Include the user's exact setting twice, even near a supported limit.
            vector<int> choices{baseline};
            for(int i=1;choices.size()<5;++i){
                for(int sign:{-1,1}){
                    const int c=rounded(baseline*pow(1.24,sign*i));
                    if(find(choices.begin(),choices.end(),c)==choices.end())choices.push_back(c);
                    if(choices.size()==5)break;
                }
            }
            mirrored(choices,1);
            return;
        }
        double center=clamp(median(reaches),25.,2200.);
        vector<int> choices;
        for(int i=-2;i<=2;++i)choices.push_back(rounded(center*pow(1.43,i)));
        mirrored(choices,1);
    }
    void refine(bool fine){
        if(!classic){
            ResponseCurve model(plan,done,baseline!=0);
            mirrored(model.propose(ranking(0,done),fine,quick),fine?5:3);
            return;
        }
        auto r=ranking(fine?FIRST:0,done);int a=r[0];
        int lo=MAX_S,hi=MIN_S;
        for(auto &b:plan){lo=min(lo,b.sens);hi=max(hi,b.sens);}
        double step=fine?1.08:1.17, extra=fine?1.115:1.26;
        vector<int> choices={a,rounded(a/step),rounded(a*step)};
        if(a==lo&&a/extra>=MIN_S+1)choices={a,rounded(a/extra),rounded(a/(extra*extra))};
        if(a==hi&&a*extra<=MAX_S-1)choices={a,rounded(a*extra),rounded(a*extra*extra)};
        // Keep three distinct, legal candidates even on the edge of the range.
        for(int i=1;i<3;i++){
            int &v=choices[i];
            int direction=a>2500?-1:1;
            if(find(choices.begin(),choices.begin()+i,v)!=choices.begin()+i)v=rounded(a*pow(step,i*direction));
            while(find(choices.begin(),choices.begin()+i,v)!=choices.begin()+i)v+=direction;
        }
        mirrored(choices,fine?5:3);
    }
    void verify(){
        int n=(int(plan.size())-last())/2;
        int a,b;
        if(n==0){
            auto r=ranking(classic?MID:0,last());
            if(!classic)ResponseCurve(plan,last(),baseline!=0).sortByMean(r);
            a=r[0];b=r[1];
        }else{
            a=plan[last()].sens;b=plan[last()+1].sens;
        }
        // AB BA BA AB, or AB BA for a first quick comparison. Always keep the same finalists.
        if((seed+n/4)&1)swap(a,b);
        for(int k=0;k<(quick&&!n?2:4);k++){
            bool flip=k==1||k==2;
            plan.push_back({flip?b:a,7+n+k,{}});plan.push_back({flip?a:b,7+n+k,{}});
        }
    }
    void commit(vector<Shot> shots){
        assert(shots.size()==PER);
        plan[done++].shots=std::move(shots);
        if(done==first())refine(false);
        else if(!quick&&done==MID)refine(true);
        else if(done==last())verify();
    }
    Report report()const{
        Report out;
        auto r=ranking(last(),done);
        out.best=r[0];out.other=r[1];
        out.a=measure(r[0],last(),done);out.b=measure(r[1],last(),done);
        for(int k=0;k<3;k++)out.detail[k]=measure(r[0],last(),done,k);
        vector<double> diff;
        for(int j=last();j<done;j+=2){
            double d=(plan[j].value()-plan[j+1].value())*(plan[j].sens==r[0]?1:-1);
            diff.push_back(d);out.wins+=d>0;
        }
        out.pairs=int(diff.size());out.gap=mean(diff);
        double ss=0;
        for(auto d:diff)ss+=pow(d-out.gap,2);
        // Descriptive paired variability guard, not a population confidence claim.
        double critical=out.pairs==2?12.706:out.pairs==4?3.182:out.pairs==6?2.571:
                        out.pairs==8?2.365:out.pairs==10?2.262:2.201;
        out.uncertainty=critical*sqrt(ss/(out.pairs*(out.pairs-1)));
        int mn=MAX_S,mx=MIN_S;
        for(auto &p:plan){mn=min(mn,p.sens);mx=max(mx,p.sens);}
        out.boundary=out.best==mn||out.best==mx;
        out.usable=out.a.rate()>=20 && out.a.hits>=(quick?6:10);
        out.reliable=!quick && out.usable && !out.boundary && out.gap>max(1.5,out.uncertainty) && out.wins*4>=out.pairs*3;
        return out;
    }
    bool complete()const{return done>=total()&&done==int(plan.size());}
    string save()const{
        ostringstream s;s<<setprecision(16)<<"VETOR5 "<<seed<<" "<<reaches.size()<<" "<<done<<" "<<plan.size()<<" "<<baseline<<" "<<quick<<" "<<classic<<" "<<aspect<<"\n";
        for(auto d:reaches)s<<d<<" ";
        s<<"\n";
        for(auto &p:plan){
            s<<p.sens<<" "<<p.pattern<<"\n";
            for(auto &x:p.shots)s<<x.type<<" "<<x.ms<<" "<<x.error<<" "<<x.radius<<"\n";
        }
        return s.str();
    }
    static bool read(istream &f,Session &dest){
        Session v;string key;int n,blocks;
        if(!(f>>key>>v.seed>>n>>v.done>>blocks)||v.done<0||v.done>blocks)return false;
        if(key=="VETOR4"||key=="VETOR5"){
            if(!(f>>v.baseline)||(v.baseline&&(v.baseline<MIN_S||v.baseline>MAX_S)))return false;
        }else if(key!="VETOR3")return false;
        if(key=="VETOR5"){
            if(!(f>>v.quick>>v.classic>>v.aspect)||(v.quick&&v.classic)||v.aspect<0||v.aspect>2)return false;
        }else v.classic=true;
        if(n!=(v.baseline?0:BASE))return false;
        int first=v.first(),last=v.last(),total=v.total();
        if(v.done<last){
            if(blocks!=(v.done<first?first:!v.quick&&v.done<MID?MID:last))return false;
        }else if(blocks<total||blocks>v.maximum()||(blocks-total)%8||blocks-v.done>8)return false;
        for(int i=0;i<n;++i){double x;if(!(f>>x)||!(x>0&&x<1e6))return false;v.reaches.push_back(x);}
        for(int i=0;i<blocks;++i){
            Block p;
            if(!(f>>p.sens>>p.pattern)||p.sens<MIN_S||p.sens>MAX_S||p.pattern<1||p.pattern>32)return false;
            if(i<v.done)for(int j=0;j<PER;++j){
                Shot x;
                if(!(f>>x.type>>x.ms>>x.error>>x.radius)||x.type<0||x.type>2||x.ms<0||x.ms>2200||
                   !(x.error>=0&&x.error<=181&&x.radius>=.1&&x.radius<=2))return false;
                p.shots.push_back(x);
            }
            v.plan.push_back(p);
        }
        int end=v.quick?last:MID;
        if(v.ranking(0,first).size()!=(v.quick?3:5) || (blocks>=end&&v.ranking(first,end).size()!=3)||
           (!v.quick&&blocks>=last&&v.ranking(MID,last).size()!=3)||
           (blocks>=total&&v.ranking(last,blocks).size()!=2))return false;
        if(v.baseline&&count_if(v.plan.begin(),v.plan.begin()+first,[&](auto &b){return b.sens==v.baseline;})!=(v.quick?1:2))return false;
        for(int i=last;i<blocks;i+=2)if(v.plan[i].sens==v.plan[i+1].sens||v.plan[i].pattern!=v.plan[i+1].pattern)return false;
        dest=std::move(v);return true;
    }
};
}

