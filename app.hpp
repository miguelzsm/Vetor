#pragma once
#include "art.hpp"
#include "options.hpp"

double now(){
    static long long hz=[](){LARGE_INTEGER i;QueryPerformanceFrequency(&i);return i.QuadPart;}();
    LARGE_INTEGER i;QueryPerformanceCounter(&i);return double(i.QuadPart)/hz;
}
Str localDate(){
    SYSTEMTIME t;GetLocalTime(&t);
    return nstr(t.wYear)+nn(t.wMonth)+nn(t.wDay)+L"-"+nn(t.wHour)+nn(t.wMinute)+nn(t.wSecond)+L"-"+nstr(t.wMilliseconds);
}
Str niceDate(const Str &s){
    if(s.size()<15)return L"";
    return s.substr(6,2)+L"/"+s.substr(4,2)+L"/"+s.substr(0,4)+L"    "+s.substr(9,2)+L"h"+s.substr(11,2);
}
const Str exercise[]={L"Microajustes",L"Flicks longos",L"Alvos móveis"};
enum Page {Home,History,Method,Intro,Break,Arena,Pause,Results,Settings,Picker,Insights,Pros};
enum Action {None,Start,Resume,Menu,Archive,Info,Audio,Begin,Leave,Again,CopySens,Export,Extend,Previous,Next,EditSens,ClearSens,
    FullMode,QuickMode,OpenSettings,MoreData,ShowResult,BackSettings,ResetVisual,
    DrawPanel=30,ColorPanel,DisplayPanel,Shape=40,Swatch=50,LenLess=60,LenMore,GapLess,GapMore,ThickLess,ThickMore,
    BorderLess,BorderMore,CenterDot,CustomSight,CustomStroke,SampleSight,SampleStroke,
    Enemy=80,CustomEnemy=85,SampleEnemy,DefaultEnemy,Fill=90,Aspect=100,Hud=110,Theme=120,Flash=130,Grid,Glow,
    PickPixel,ApplyPixel,CancelPixel,
    OpenPros=145,ProQuery,ProDpi,ProErase,ProClearDpi,ProReset,ProApply,ProCopy,ProSource,ProPrev,ProNext,
    ProFilter=160,ProPreset=165,ProSort=170,ProRow=180,PlotPoint=200,Entry=1000};
#include "profiles.hpp"
struct Hot {Box area;int action;};
const Str stageNames[]={L"Exploração",L"Afinação",L"Confirmação"};
struct InfoFile {Str name;Session data;};

vector<BYTE> makeTone(bool hit){
    int len=hit?2350:1950;
    vector<BYTE> buf(44+len*2);
    auto u32=[&](int pos,DWORD x){memcpy(&buf[pos],&x,4);};
    memcpy(&buf[0],"RIFF",4);u32(4,(DWORD)buf.size()-8);memcpy(&buf[8],"WAVEfmt ",8);
    u32(16,16);u32(20,65537);u32(24,44100);u32(28,88200);u32(32,16*65536+2);
    memcpy(&buf[36],"data",4);u32(40,len*2);double p=0;
    for(int i=0;i<len;i++){
        double t=double(i)/len;
        p+=(hit?(730+610*min(1.,t*5)):(294-130*t))*6.28318530718/44100;
        auto y=(short)(5600*sin(p)*min(1.,t*45)*exp(-5*t)*(1-t));
        memcpy(&buf[44+i*2],&y,2);
    }
    return buf;
}
void tone(bool good){
    static vector<BYTE> pos=makeTone(true),neg=makeTone(false);
    PlaySoundW((LPCWSTR)(good?pos:neg).data(),nullptr,SND_MEMORY|SND_ASYNC|SND_NODEFAULT);
}
struct App {
    HWND h=nullptr;
    WINDOWPLACEMENT saved{sizeof(WINDOWPLACEMENT)};
    LONG_PTR style=0;
    int width=1160,height=740,hover=0,pageNumber=0,selected=-1;
    bool screen=false,locked=false,raw=false,audio=true,dirty=true,testing=false,ioFailed=false;
    POINT original{};
    Page page=Home;
    vector<Hot> buttons;
    vector<InfoFile> history;
    fs::path data;
    Session s,otherMode;
    Preferences prefs;
    ProfileBook pros;
    bool quick=false;
    Page settingsReturn=Home;
    int panel=0,samplePart=0;
    SampleImage sample;
    Str sensInput;
    int savedSens=0,caret=0,anchor=0;
    bool editing=false;
    Str toast,reason;
    double toastUntil=0;
    bool reference=false,showing=false,lastGood=false,repeat=false;
    vector<Trial> set;
    vector<Shot> hits;
    Camera cam,origin;
    int pos=0,dx=0,dy=0,idle=0;
    double appeared=0,ready=0,feedback=0,prevFrame=0,seenTime=0;
    Str feedbackLabel;
    float lastX=0,lastY=0;
    int phase()const{return s.done<s.first()?0:s.done<s.last()?1:2;}
    int total()const{return max(s.total(),int(s.plan.size()));}
    int value()const{return s.plan.at(s.done).sens;}
    bool resume()const{return !s.plan.empty()&&!s.complete();}
    bool pending(bool isQuick)const{
        const auto &v=isQuick==quick?s:otherMode;
        return !v.plan.empty()&&!v.complete();
    }
    void setMode(bool shorter){
        if(quick!=shorter){swap(s,otherMode);quick=shorter;}
        dirty=true;writeData(L"modo.txt",quick?"1":"0");
    }
    bool blind()const{return reference&&!s.baseline;}
    int entered()const{return parseSensitivity(sensInput);}
    void editFocus(){
        editing=true;anchor=0;caret=(int)sensInput.size();dirty=true;toastUntil=0;
    }
    void resetInput(int v){
        sensInput=v?sensText(v):L"";
        anchor=caret=(int)sensInput.size();dirty=true;
    }
    void finishEdit(){
        editing=false;dirty=true;
        int v=entered();
        if(v<0)return;
        resetInput(v);
        if(v!=savedSens){
            if(writeData(L"sens.txt",to_string(v)))savedSens=v;
            else message(L"Não foi possível guardar a sens para a próxima vez.");
        }
    }
    void replaceInput(const Str& insert){
        int i=min(caret,anchor),n=abs(caret-anchor);
        if(sensInput.size()-n+insert.size()>9){message(L"Usa um valor como 0.35 ou 0,35.");return;}
        sensInput.replace(i,n,insert);anchor=caret=i+(int)insert.size();dirty=true;toastUntil=0;
    }
    void typeChar(wchar_t c){
        if(page==Pros){if(c>=32&&c!=127&&pros.field)proInsert(Str(1,c));return;}
        if(!editing||page!=Home)return;
        if((c>='0'&&c<='9')||c==L'.'||c==L',')replaceInput(Str(1,c));
        else if(c>=32&&c!=127)message(L"Escreve a sensibilidade com ponto ou vírgula.");
    }
    Str clipboardText(){
        if(!OpenClipboard(h))return L"";
        HANDLE clip=GetClipboardData(CF_UNICODETEXT);Str val;
        if(clip){
            auto text=(const wchar_t*)GlobalLock(clip);
            if(text){
                for(size_t i=0;i<min(size_t(80),GlobalSize(clip)/sizeof(wchar_t))&&text[i];++i)val+=text[i];
                GlobalUnlock(clip);
            }
        }
        CloseClipboard();
        auto first=val.find_first_not_of(L" \r\n\t");
        if(first!=Str::npos)val=val.substr(first,val.find_last_not_of(L" \r\n\t")-first+1);
        return val;
    }
    void pasteInput(){
        Str val=clipboardText();
        if(val.size()>9||parseSensitivity(val)<=0){message(L"Cola uma sens válida, por exemplo 0,35.");return;}
        replaceInput(val);
    }
    bool fieldKey(int k,bool ctrl,bool shift){
        if(page==Pros)return proKey(k,ctrl,shift);
        if(page!=Home)return false;
        if(k==VK_TAB){
            if(editing)finishEdit();else editFocus();
            return true;
        }
        if(!editing)return false;
        int n=(int)sensInput.size();
        if(k==VK_ESCAPE){editing=false;resetInput(savedSens);}
        else if(k==VK_RETURN){if(entered()<0)message(L"Usa de 0,010 a 5,000 ou deixa o campo vazio.");else finishEdit();}
        else if(ctrl&&k=='A'){anchor=0;caret=n;}
        else if(ctrl&&k=='V')pasteInput();
        else if(k==VK_HOME||k==VK_END||k==VK_LEFT||k==VK_RIGHT){
            if(k==VK_HOME)caret=0;
            else if(k==VK_END)caret=n;
            else if(!shift&&anchor!=caret)caret=k==VK_LEFT?min(anchor,caret):max(anchor,caret);
            else caret=clamp(caret+(k==VK_LEFT?-1:1),0,n);
            if(!shift)anchor=caret;
        }else if(k==VK_BACK||k==VK_DELETE){
            if(caret==anchor)anchor=clamp(caret+(k==VK_BACK?-1:1),0,n);
            replaceInput(L"");
        }
        dirty=true;return true;
    }
    void message(const Str &v){toast=v;toastUntil=now()+2.8;dirty=true;}
    void go(Page p){
        if(editing)finishEdit();
        if(page==Pros)proFocus(None);
        page=p;hover=0;buttons.clear();dirty=true;toastUntil=0;
        if(!testing)SetCursor(LoadCursor(nullptr,IDC_ARROW));
    }
    void load(){
        PWSTR dir=nullptr;
        if(FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&dir))){ioFailed=true;return;}
        data=fs::path(dir)/L"VetorAim";CoTaskMemFree(dir);
        error_code ec;
        if(!fs::exists(data,ec))return;
        ifstream proDpi(data/L"dpi.txt");int dpi=0;
        if(proDpi>>dpi&&dpi>=50&&dpi<=100000)pros.dpi=nstr(dpi);
        pros.savedDpi=pros.dpi;
        ifstream visuals(data/L"visual.txt");prefs.read(visuals);PURPLE=themes[prefs.theme];
        ifstream mode(data/L"modo.txt");int m=0;if(mode>>m)quick=m==1;
        for(bool fast:{false,true}){
            ifstream file(data/(fast?L"rapido.dat":L"atual.dat"));Session temp;
            if(Session::read(file,temp)&&temp.quick==fast&&!temp.complete())(quick==fast?s:otherMode)=std::move(temp);
        }
        ifstream settings(data/L"som.txt");int vol=1;if(settings>>vol)audio=vol!=0;
        ifstream pref(data/L"sens.txt");int initial=0;
        if(pref>>initial&&initial>=MIN_S&&initial<=MAX_S){savedSens=initial;resetInput(initial);}
        for(fs::directory_iterator it(data,ec),end;!ec&&it!=end;it.increment(ec)){
            auto p=it->path();
            if(p.extension()!=L".vtr")continue;
            ifstream f(p);Session old;
            if(Session::read(f,old)&&old.complete())history.push_back({p.stem().wstring(),std::move(old)});
        }
        sort(history.begin(),history.end(),[](auto &a,auto &b){return a.name>b.name;});
    }
    bool writeData(const Str &name,const string& bytes){
        if(testing)return true;
        if(data.empty())return false;
        error_code ec;fs::create_directories(data,ec);if(ec)return false;
        fs::path file=data/name,tmp=data/(name+L".tmp");
        ofstream out(tmp,ios::trunc|ios::binary);out<<bytes;out.close();
        return out&&MoveFileExW(tmp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
    }
    void save(){
        ioFailed=!writeData(s.quick?L"rapido.dat":L"atual.dat",s.save());
        if(s.complete()){
            history.insert(history.begin(),{localDate(),s});selected=0;pageNumber=0;
            if(!writeData(history[0].name+L".vtr",s.save()))ioFailed=true;
        }
    }
    void copy(int sens){
        Str v=sensText(sens);SIZE_T size=(v.size()+1)*sizeof(wchar_t);
        bool ok=false;
        if(OpenClipboard(h)){
            HGLOBAL mem=GlobalAlloc(GMEM_MOVEABLE,size);void *p=mem?GlobalLock(mem):nullptr;
            if(p){memcpy(p,v.c_str(),size);GlobalUnlock(mem);if(EmptyClipboard()&&SetClipboardData(CF_UNICODETEXT,mem))ok=true;}
            if(!ok&&mem)GlobalFree(mem);
            CloseClipboard();
        }
        message(ok?L"Copiado  ·  "+v:L"Não foi possível copiar.");
    }
    void exportCsv(){
        if(selected<0)return;
        auto& current=history.at(selected);
        wchar_t file[MAX_PATH]=L"Vetor.csv";
        OPENFILENAMEW dialog{};dialog.lStructSize=sizeof(dialog);dialog.hwndOwner=h;
        dialog.lpstrFilter=L"CSV (*.csv)\0*.csv\0\0";dialog.lpstrFile=file;dialog.nMaxFile=MAX_PATH;
        dialog.lpstrDefExt=L"csv";dialog.Flags=OFN_OVERWRITEPROMPT|OFN_NOCHANGEDIR|OFN_PATHMUSTEXIST;
        if(!GetSaveFileNameW(&dialog))return;
        ofstream f(fs::path(file),ios::binary);f<<"\xEF\xBB\xBF" "ronda;fase;sens;teste;tempo_ms;acerto;erro_graus;raio_graus;pontos;padrao;modo;formato;sens_inicial\r\n";
        auto dec=[](double d){string x=to_string(d);replace(x.begin(),x.end(),'.',',');return x;};
        int i=0;
        for(auto &b:current.data.plan){
            for(auto &z:b.shots){
                f<<i+1<<";"<<(i<current.data.first()?"exploracao":i<current.data.last()?"afinacao":"confirmacao")<<";"<<dec(b.sens*.001)
                 <<";"<<(z.type==0?"micro":z.type==1?"flick":"movel")<<";"<<z.ms<<";"<<z.hit()<<";"
                 <<dec(z.error)<<";"<<dec(z.radius)<<";"<<dec(z.score())<<";"<<b.pattern<<";"
                 <<(current.data.quick?"rapido":current.data.classic?"original":"completo")<<";"
                 <<(current.data.aspect==1?"16x10 esticado":current.data.aspect==2?"4x3 esticado":"16x9")<<";"
                 <<(current.data.baseline?dec(current.data.baseline*.001):"auto")<<"\r\n";
            }
            ++i;
        }
        f.close();message(f?L"Resultados guardados em CSV.":L"Não foi possível guardar o ficheiro.");
    }
    void full(bool on){
        if(on==screen||testing)return;
        screen=on;
        if(on){
            GetWindowPlacement(h,&saved);style=GetWindowLongPtr(h,GWL_STYLE);
            MONITORINFO m{sizeof(m)};GetMonitorInfo(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&m);
            auto rc=m.rcMonitor;
            SetWindowLongPtr(h,GWL_STYLE,WS_VISIBLE|WS_POPUP|WS_CLIPCHILDREN);
            SetWindowPos(h,HWND_TOP,rc.left,rc.top,rc.right-rc.left,rc.bottom-rc.top,SWP_FRAMECHANGED|SWP_SHOWWINDOW);
        }else{
            SetWindowLongPtr(h,GWL_STYLE,style);SetWindowPlacement(h,&saved);
            SetWindowPos(h,nullptr,0,0,0,0,SWP_NOZORDER|SWP_FRAMECHANGED|SWP_NOMOVE|SWP_NOSIZE);
        }
    }
    void lock(bool on){
        if(on==locked)return;
        locked=on;
        if(testing)return;
        if(on){
            GetCursorPos(&original);SetCursor(nullptr);
            POINT pt{width/2,height/2};ClientToScreen(h,&pt);
            RECT bounds{pt.x-1,pt.y-1,pt.x+2,pt.y+2};
            ClipCursor(&bounds);
            SetThreadExecutionState(ES_DISPLAY_REQUIRED|ES_CONTINUOUS);
        }else{
            ClipCursor(nullptr);SetCursorPos(original.x,original.y);SetCursor(LoadCursor(nullptr,IDC_ARROW));
            SetThreadExecutionState(ES_CONTINUOUS);
        }
    }
    void pause(const Str &why=L""){
        if(page!=Arena)return;
        reason=why;go(Pause);lock(false);
    }
    void startBlock(double t){
        if(!raw){message(L"Raw Input indisponível. Volta a ligar o rato e reinicia a app.");return;}
        if(!testing && GetForegroundWindow()!=h)return;
        reference=s.plan.empty();
        if(reference)s.reaches.clear();
        else set=s.trials(s.done);
        pos=idle=dx=dy=0;hits.clear();cam=Camera();origin=cam;showing=repeat=false;
        ready=t+1.15;feedback=0;prevFrame=0;feedbackLabel.clear();
        go(Arena);lock(true);
    }
    void action(int a){
        if(a>=PlotPoint&&a<Entry)return;
        if(a==EditSens){editFocus();return;}
        if(a==ClearSens){resetInput(0);finishEdit();return;}
        if(editing)finishEdit();
        if(a>=OpenPros&&a<PlotPoint){proAction(a);return;}
        if(a>=Entry&&a-Entry<int(history.size())){selected=a-Entry;go(Results);return;}
        if(a>=BackSettings&&a<Entry){visualAction(a);return;}
        switch(a){
        case QuickMode:case FullMode:setMode(a==QuickMode);break;
        case OpenSettings:if(page!=Settings){settingsReturn=page;go(Settings);}break;
        case MoreData:go(Insights);break;
        case ShowResult:go(Results);break;
        case Audio:audio=!audio;if(audio&&!testing)tone(true);writeData(L"som.txt",audio?"1":"0");dirty=true;break;
        case Menu:case Leave:go(Home);lock(false);full(false);break;
        case Archive:pageNumber=0;go(History);break;
        case Info:go(Method);break;
        case Start:case Again:
            if(page!=Home){go(Home);break;}
            if(!raw){message(L"Raw Input indisponível. Liga um rato e reinicia a app.");break;}
            if(entered()<0){editFocus();message(L"Usa de 0,010 a 5,000 ou deixa o campo vazio.");break;}
            if(resume()&&!testing&&MessageBoxW(h,L"Substituir a sessão em curso por uma nova calibração?",L"Vetor",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES)break;
            go(Intro);full(true);break;
        case Resume:go(Break);full(true);break;
        case Begin:
            if(page==Intro){s=Session{};s.baseline=entered();s.quick=quick;s.aspect=prefs.aspect;s.seed=uint32_t(GetTickCount64()^uint64_t(now()*1e6));}
            startBlock(now());break;
        case CopySens:copy(history.at(selected).data.report().best);break;
        case Export:exportCsv();break;
        case Extend:
            if(selected<0||pending(history.at(selected).data.quick)||history.at(selected).data.done>=history.at(selected).data.maximum())break;
            setMode(history.at(selected).data.quick);
            s=history.at(selected).data;s.verify();save();go(Break);full(true);break;
        case Previous:pageNumber=max(0,pageNumber-1);dirty=true;break;
        case Next:if((pageNumber+1)*6<int(history.size()))pageNumber++;dirty=true;break;
        }
    }
    void key(int k){
        if(page==Picker){
            if(k==VK_ESCAPE)action(CancelPixel);
            else if(k==VK_RETURN)action(ApplyPixel);
            else {sample.nudge((k==VK_RIGHT)-(k==VK_LEFT),(k==VK_DOWN)-(k==VK_UP));dirty=true;}
            return;
        }
        if(k==VK_ESCAPE){
            if(page==Arena)pause();
            else if(page==Pause)action(Begin);
            else if(page==Settings)action(BackSettings);
            else if(page==Insights)action(ShowResult);
            else if(page==Results)action(Archive);
            else if(page!=Home)action(Leave);
        }else if(k=='M'&&page!=Arena)action(Audio);
        else if(k==VK_SPACE||k==VK_RETURN){
            if(page==Home)action(resume()?Resume:Start);
            else if(page==Intro||page==Break||page==Pause)action(Begin);
            else if(page==Results&&!resume())action(Again);
        }
    }
    void advance(double t){
        if(page!=Arena)return;
        if(prevFrame&&t-prevFrame>.24&&showing){pause(L"A imagem parou por instantes. A ronda vai recomeçar.");return;}
        prevFrame=t;
        if(showing){
            if(t-appeared>(reference?5.:LIMIT))shoot(t,true);
            return;
        }
        if(t<ready)return;
        if((reference&&pos==BASE)||(!reference&&hits.size()==PER)){
            lock(false);
            if(!reference)s.commit(hits);
            else if(s.baseline)s.coarse();
            save();
            if(s.complete()){go(Results);full(false);}
            else go(Break);
            return;
        }
        dx=dy=0;origin=cam;appeared=t;seenTime=0;showing=true;repeat=false;
    }
    Vec where(double dt)const{
        if(reference)return origin.local(s.reachAngle(pos),0);
        return set[pos].position(origin,dt);
    }
    void rawMove(int mx,int my,bool click,double t){
        if(page!=Arena||!locked)return;
        if(showing){dx+=mx;dy+=my;}
        if(!blind())cam.move(mx,my,reference?s.baseline:value());
        if(click&&showing)shoot(t,false);
    }
    void shoot(double t,bool timeout){
        int ms=(int)min(2200.,round((t-appeared)*1000.));
        if(ms<85&&reference)return;
        if(timeout||(!reference&&ms>=2200)){
            if(reference||++idle>=2){pause(L"Sem disparos. Podes repetir esta ronda.");return;}
            ms=2200;
        }else idle=0;
        showing=false;feedback=t;ready=t+(blind()?.58:.27);feedbackLabel.clear();
        if(blind()){
            repeat=!s.acceptReach(dx,dy);lastGood=!repeat;
            if(repeat){feedbackLabel=L"Move o rato na direção do alvo antes do clique.";ready=t+1.5;}
            else {pos++;feedbackLabel=L"Movimento registado";}
        }else if(reference){
            lastGood=cam.error(where(seenTime))<=1.26;
            ++pos;
        }else{
            auto &tr=set[pos];
            // Use the last displayed position of a moving target and all mouse reports up to the button.
            double err=cam.error(where(seenTime));
            Shot z{tr.type,ms,err,tr.r};lastGood=z.hit();
            if(pos>=TRAIN)hits.push_back(z);
            ++pos;
        }
        if(audio&&!testing)tone(lastGood);
    }
    int at(int px,int py)const{
        float k=min(width/W,height/H);
        if(k<=0)return None;
        float x=(px-(width-W*k)*.5f)/k,y=(py-(height-H*k)*.5f)/k;
        for(auto &bt:buttons)if(x>=bt.area.left&&x<bt.area.right&&y>=bt.area.top&&y<bt.area.bottom)return bt.action;
        return None;
    }
    void button(Draw&d,int act,float x,float y,float w,float h,const Str&label,bool primary=false,bool arr=false);
    void nav(Draw&d);
    void home(Draw&d);
    void method(Draw&d);
    void archive(Draw&d);
    void result(Draw&d);
    void settings(Draw&d);
    void insights(Draw&d);
    void picker(Draw&d);
    void proPage(Draw&d);
    void proAction(int a);
    void proFocus(int field);
    void proInsert(const Str& s);
    bool proKey(int k,bool ctrl,bool shift);
    void visualAction(int a);
    void pickAt(int px,int py){
        float k=min(width/W,height/H);
        sample.point((px-(width-W*k)*.5f)/k,(py-(height-H*k)*.5f)/k);dirty=true;
    }
    void step(Draw&d);
    void range(Draw&d,double t);
    void paint(ID2D1RenderTarget* rt,double t);
};

