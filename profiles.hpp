#pragma once
#include <cwctype>
#include <shellapi.h>

// Units are ten-thousandths here, thousandths in the calibration engine.
enum class Source {ValDB,ProSettings};
struct PlayerProfile {
    const wchar_t *name,*team,*id;
    int dpi,units;
    Source source;
    int64_t product()const{return int64_t(dpi)*units;}
    double edpi()const{return product()/10000.;}
    Str sens()const{return number(units/10000.,units%10?4:3);}
    Str teamName()const{
        if(!team[0])return L"—";
        return wcscmp(team,L"Free Agent")==0?L"Sem equipa":team;
    }
    Str link()const{
        return (source==Source::ValDB?L"https://valdb.gg/player/":L"https://prosettings.net/players/")+Str(id)+L"/";
    }
    int forDpi(int target)const{
        if(!target)target=dpi;
        if(target<50||target>100000)return -1;
        const int64_t denominator=10LL*target;
        int64_t value=(product()+denominator/2)/denominator;
        if(product()<MIN_S*denominator||product()>MAX_S*denominator)return -1;
        return int(value);
    }
};
constexpr PlayerProfile roster[]={
#include "players.inc"
};
constexpr int profileCount=sizeof(roster)/sizeof(roster[0]);
constexpr int profileRows=8;
constexpr int dpiTypes[]={0,400,800,1600,-1};

Str proFold(const Str &value){
    Str result;
    for(auto ch:value){
        if(ch==L'ü'||ch==L'Ü')ch=L'u';
        if(ch==L'’')ch=L'\'';
        if(ch!=L' '&&ch!=L'.'&&ch!=L'-'&&ch!=L'_'&&ch!=L'\'')result+=wchar_t(towlower(ch));
    }
    return result;
}
struct ProfileBook {
    Str query,dpi,savedDpi;
    int field=0,caret=0,anchor=0,wheel=0;
    int filter=0,sortBy=-1,offset=0,chosen=0;
    bool descending=false;
    vector<int> matches;
    ProfileBook(){rebuild();}
    Str& input(){return field==ProDpi?dpi:query;}
    int numericDpi()const{
        if(dpi.empty())return 0;
        int n=0;
        for(auto c:dpi){
            if(c<L'0'||c>L'9'||n>10000)return -1;
            n=n*10+(c-L'0');
        }
        return n>=50&&n<=100000?n:-1;
    }
    int count()const{return int(matches.size());}
    int lastPage()const{return (max(0,count()-1)/profileRows)*profileRows;}
    const PlayerProfile* selected()const{
        return chosen>=0&&chosen<count()?&roster[matches[chosen]]:nullptr;
    }
    void turn(int pages){
        int next=clamp(offset+pages*profileRows,0,lastPage());
        if(next!=offset){offset=next;chosen=offset;}
    }
    void move(int delta){
        if(!count())return;
        chosen=clamp(chosen+delta,0,count()-1);
        offset=chosen/profileRows*profileRows;
    }
    void rebuild(){
        matches.clear();
        const auto find=proFold(query);
        for(int i=0;i<profileCount;i++){
            const auto &p=roster[i];
            if(filter==4&&(p.dpi==400||p.dpi==800||p.dpi==1600))continue;
            if(dpiTypes[filter]>0&&p.dpi!=dpiTypes[filter])continue;
            if(!find.empty()&&proFold(p.name).find(find)==Str::npos&&proFold(p.teamName()).find(find)==Str::npos&&
               proFold(p.id).find(find)==Str::npos&&nstr(p.dpi)!=find)continue;
            matches.push_back(i);
        }
        if(sortBy>=0){
            stable_sort(matches.begin(),matches.end(),[&](int a,int b){
                const auto &p=roster[descending?b:a],&q=roster[descending?a:b];
                if(sortBy==0)return proFold(p.name)<proFold(q.name);
                if(sortBy==1)return proFold(p.teamName())<proFold(q.teamName());
                if(sortBy==2)return p.dpi<q.dpi;
                if(sortBy==3)return p.units<q.units;
                return p.product()<q.product();
            });
        }
        offset=wheel=0;chosen=count()?0:-1;
    }
};
