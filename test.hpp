#pragma once
#include <iostream>

void render(App& a,Str file,int w=1160,int h=740,double t=0){
    IWICBitmap* bitmap=nullptr;ID2D1RenderTarget *tr=nullptr;
    HRESULT hr=images->CreateBitmap(w,h,GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&bitmap);
    assert(SUCCEEDED(hr));
    auto props=RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),96,96);
    hr=factory->CreateWicBitmapRenderTarget(bitmap,props,&tr);assert(SUCCEEDED(hr));
    a.width=w;a.height=h;a.paint(tr,t);
    hr=tr->EndDraw();assert(SUCCEEDED(hr));
    IWICStream *stream=nullptr;IWICBitmapEncoder *encoder=nullptr;IWICBitmapFrameEncode *frame=nullptr;
    assert(SUCCEEDED(images->CreateStream(&stream)));
    assert(SUCCEEDED(stream->InitializeFromFilename((file+L".png").c_str(),GENERIC_WRITE)));
    assert(SUCCEEDED(images->CreateEncoder(GUID_ContainerFormatPng,nullptr,&encoder)));
    assert(SUCCEEDED(encoder->Initialize(stream,WICBitmapEncoderNoCache)));
    assert(SUCCEEDED(encoder->CreateNewFrame(&frame,nullptr)));
    assert(SUCCEEDED(frame->Initialize(nullptr)));
    assert(SUCCEEDED(frame->SetSize(w,h)));
    WICPixelFormatGUID fmt=GUID_WICPixelFormat32bppBGRA;
    frame->SetPixelFormat(&fmt);
    assert(SUCCEEDED(frame->WriteSource(bitmap,nullptr)));
    assert(SUCCEEDED(frame->Commit()));assert(SUCCEEDED(encoder->Commit()));
    drop(frame);drop(encoder);drop(stream);drop(tr);drop(bitmap);
}
void tests(){
    Camera test;test.move(1000,-100,350);
    assert(abs(test.yaw-24.5)<1e-8&&abs(test.pitch+2.45)<1e-8);
    auto point=test.view(test.local(51.5,0));
    assert(abs(point.x/point.z-tan(51.5*RAD))<1e-8);
    assert(abs(test.error(test.local(0,.64))-.64)<1e-7);
    Shot pass{0,540,.6,.6},fail{0,540,.601,.6},expired{0,2200,0,.7},fast{0,50,0,.7};
    assert(pass.hit()&&!fail.hit()&&pass.score()>fail.score()&&!expired.hit()&&fast.score()==0);
    int target=346;
    for(int j=0;j<120;++j){
        Session s;s.seed=j+9;
        double scale=j==0?7:j==1?3500:320;
        assert(!s.acceptReach(-s.reachAngle(0)*100,0));assert(!s.acceptReach(0,0));
        for(int i=0;i<BASE;++i)assert(s.acceptReach(1000*s.reachAngle(i)/(.07*scale),0));
        for(int k=0;k<MAX_BLOCKS;++k){
            int counts[3]={};int sens=s.plan[k].sens;
            auto batch=s.trials(k);assert(batch.size()==14);
            vector<Shot> shots;
            for(int i=2;i<14;i++){
                auto tr=batch[i];counts[tr.type]++;
                double d=abs(log(double(sens)/target));
                shots.push_back({tr.type,400+int(200*min(d,2.)),min(d*.84,6.),tr.r});
            }
            assert(counts[0]==4&&counts[1]==4&&counts[2]==4);
            s.commit(shots);
            if(j<4){
                Session a;istringstream f(s.save());
                assert(Session::read(f,a)&&a.done==s.done&&a.plan.size()==s.plan.size());
            }
            if(k+1>=TOTAL&&(k+1-TOTAL)%8==0){
                assert(s.complete());auto z=s.report();
                assert(z.a.count==(k+1-LAST)*6&&z.a.count==z.b.count&&z.best!=z.other);
                if(j>=2)assert(abs(target-z.best)<16&&z.usable);
                if(k+1<MAX_BLOCKS)s.verify();
            }
        }
    }
    cout<<"PASS camera, scoring, 120 schedules (5520 blocks), serialization, selection and extension.\n";
}
void checks(){
    Session empty;istringstream wrong("VETOR3 1 8 15 1000");
    assert(!Session::read(wrong,empty));
    for(int test=0;test<6;++test){
        Session s;s.seed=test;
        s.reaches.assign(BASE,300.0);s.coarse();
        int optimum=test<3?300:test==3?94:test==4?945:5000;
        for(int i=0;i<TOTAL;++i){
            int current=s.plan[i].sens;
            auto b=s.trials(i);
            vector<Shot> shots;
            for(int j=TRAIN;j<TRAIN+PER;++j){
                double diff=abs(log(current/double(optimum)));
                if(test==1)diff=0;
                Shot hit{b[j].type,test==0?2200:400+int(90*diff),min(5.,diff*2.7),b[j].r};
                shots.push_back(hit);
            }
            s.commit(shots);
        }
        auto r=s.report();
        if(test==0)assert(!r.usable&&!r.reliable);
        if(test==1)assert(!r.reliable&&r.gap==0);
        if(test==2)assert(r.best==300&&r.gap<1.5&&!r.reliable);
        if(test==3||test==4)assert(abs(r.best-double(optimum))<.08*optimum&&r.reliable);
        if(test==5)assert(r.boundary&&!r.reliable);
        for(int i=LAST;i<TOTAL;i+=2){
            auto one=s.trials(i),two=s.trials(i+1);
            auto summarize=[](auto& v){
                vector<array<double,5>> q;
                assert(v.size()==TRAIN+PER);
                // Warm-up can start on either side. Both moves must match exactly up to reflection.
                double orientation=v[0].x>0?1.:-1.;
                for(int j=0;j<TRAIN+PER;++j){
                    const auto &t=v[j];
                    q.push_back({double(t.type),j<TRAIN?t.x*orientation:t.x,t.y,t.r,t.speed});
                }
                assert(q[0][1]==12. && q[1][1]==-12.);
                sort(q.begin()+TRAIN,q.end());return q;
            };
            assert(summarize(one)==summarize(two));
        }
    }
    cout<<"PASS rejected corrupt data, no hits, tie, clear winner, both search directions, boundary and identical paired difficulty.\n";
}
void manualChecks(){
    assert(parseSensitivity(L"")==0&&parseSensitivity(L"0,35")==350);
    assert(parseSensitivity(L"0.350")==350&&parseSensitivity(L".183")==183);
    assert(parseSensitivity(L"1.2")==1200&&parseSensitivity(L"5")==5000);
    for(Str v:{L"0",L".",L"1.23.1",L"5.001",L"-1",L"0,9125",L"0,001",L"12",L"abc"})assert(parseSensitivity(v)==-1);
    for(int val=MIN_S;val<=MAX_S;val++){
        Session demo;demo.seed=val;demo.baseline=val;demo.coarse();
        assert(demo.plan.size()==FIRST&&demo.ranking(0,FIRST).size()==5);
        assert(count_if(demo.plan.begin(),demo.plan.end(),[&](auto &b){return b.sens==val;})==2);
    }
    Session legacy,original;original.seed=73;original.reaches.assign(BASE,370.);original.coarse();
    auto old=original.save();
    old.replace(0,old.find('\n'),"VETOR3 73 8 0 10");
    istringstream back(old);assert(Session::read(back,legacy)&&!legacy.baseline&&legacy.plan.size()==FIRST);
    App a;a.testing=true;a.raw=true;
    a.action(EditSens);for(auto c:Str(L"0,350"))a.typeChar(c);
    assert(a.entered()==350&&a.editing);a.fieldKey(VK_RETURN,false,false);assert(a.savedSens==350&&a.sensInput==L"0.350");
    render(a,L"manual");assert(a.at(235,330)==ClearSens);
    a.action(EditSens);a.typeChar(L'8');a.action(Start);assert(a.page==Home&&a.editing);
    a.fieldKey(VK_ESCAPE,false,false);assert(a.entered()==350);
    a.action(ClearSens);assert(!a.entered()&&!a.savedSens);
    a.action(EditSens);for(auto c:Str(L".35"))a.typeChar(c);
    a.action(Start);assert(a.page==Intro&&a.savedSens==350);render(a,L"configured");
    a.action(Begin);assert(a.page==Arena&&a.reference&&!a.blind()&&a.s.baseline==350);
    double t=0;
    for(int i=0;i<BASE;i++){
        t=a.ready+.001;a.advance(t);
        if(!i)render(a,L"manualRange",1280,720,t+.05);
        int dx=int(round(a.s.reachAngle(i)/(.35*YAW)));double before=a.cam.yaw;
        a.rawMove(dx,0,true,t+.32);
        assert(a.lastGood&&abs((a.cam.yaw-before)-dx*.35*YAW)<1e-8);
    }
    a.advance(a.ready+.001);assert(a.page==Break&&a.resume()&&a.s.reaches.empty()&&a.s.done==0);
    a.action(Leave);render(a,L"resume");assert(a.at(486,330)==Resume);
    a.action(ClearSens);a.action(Resume);a.action(Begin);assert(!a.reference&&a.s.baseline==350);
    for(int i=0;i<TOTAL;i++){
        vector<Shot> batch;
        for(int j=0;j<PER;j++)batch.push_back({j%3,410+abs(a.value()-320),.1,.7});
        a.s.commit(batch);
        istringstream text(a.s.save());Session restored;assert(Session::read(text,restored));
        assert(restored.baseline==350&&restored.done==i+1);
    }
    assert(a.s.measure(350,0,FIRST).count==24);
    a.save();a.go(Results);render(a,L"manualResult");
    cout<<"PASS manual input, 4991 starting values, exact mouse rotation, 24 baseline trials, manual resume and old format.\n";
}
void modes(){
    for(int t=0;t<80;t++){
        Session a;a.quick=true;a.aspect=t%3;a.seed=t;
        if(t%2)a.baseline=t==1?10:t==3?5000:300;
        else a.reaches.assign(BASE,t?300.:2100.);
        a.coarse();int s1=0,s2=0;
        for(int i=0;i<26;i++){
            vector<Shot> hits;auto trials=a.trials(i);
            for(int j=TRAIN;j<PER+TRAIN;j++)hits.push_back({trials[j].type,385+j,abs(log(a.plan[i].sens/331.)),trials[j].r});
            a.commit(hits);
            Session b;istringstream saved(a.save());assert(Session::read(saved,b));
            assert(b.done==i+1&&b.quick&&b.aspect==a.aspect&&a.plan.size()==b.plan.size());
            if(a.complete()){
                auto z=a.report();
                if(i==9){s1=z.best;s2=z.other;}
                assert(z.best==s1&&z.other==s2&&z.pairs==(i+1-6)/2&&!z.reliable);
                assert(z.a.count==z.b.count&&z.a.count==z.pairs*PER);
                if(i<25)a.verify();
            }
        }
    }
    App a;a.testing=true;a.raw=true;a.s.baseline=200;a.s.coarse();
    a.action(QuickMode);assert(!a.resume()&&a.quick);
    a.action(OpenSettings);render(a,L"settings");assert(a.at(160,194)==DrawPanel);
    a.action(ColorPanel);a.action(Enemy+1);a.action(Fill+1);render(a,L"contornos");
    a.action(DisplayPanel);a.action(Theme+2);a.action(Aspect+2);a.action(Hud+1);render(a,L"screen");
    Preferences copy;istringstream p(a.prefs.serialize());assert(copy.read(p)&&copy.serialize()==a.prefs.serialize());
    istringstream invalid("OPTIONS1 -4 77 10");assert(!copy.read(invalid));
    a.action(DrawPanel);a.action(Shape+3);a.action(CenterDot);a.action(LenMore);a.action(BorderLess);
    assert(a.prefs.len==6&&a.prefs.border==0&&a.prefs.center==1);
    a.action(BackSettings);render(a,L"shortHome");
    assert(a.at(511,150)==QuickMode&&a.at(330,151)==FullMode);
    assert(a.sample.load(L"shortHome.png"));a.samplePart=2;a.go(Picker);
    a.sample.x=140;a.sample.y=330;render(a,L"picker");
    a.sample.x=12;a.sample.y=12;assert(a.sample.selected()==BACK);
    a.key(VK_RIGHT);a.key(VK_UP);assert(a.sample.x==13&&a.sample.y==11);
    a.action(ApplyPixel);assert(a.prefs.highlights[1]==BACK&&a.sample.pixels.empty());
    a.action(DefaultEnemy);assert(a.prefs.highlights[1]==enemyPresets[1]);
    a.action(BackSettings);a.resetInput(350);a.action(Start);render(a,L"shortIntro");a.action(Begin);
    assert(a.s.aspect==2&&a.s.quick&&a.reference);
    for(int i=0;i<8;i++){
        double t=a.ready+.001;a.advance(t);a.rawMove(int(round(a.s.reachAngle(i)/.0245)),0,true,t+.32);
    }
    double t=a.ready+.001;a.advance(t);assert(a.page==Break&&a.total()==10);
    a.action(Leave);a.action(FullMode);assert(a.resume()&&a.s.baseline==200);
    a.action(QuickMode);assert(a.resume()&&a.s.baseline==350);a.action(Resume);
    for(int i=0;i<10;i++){
        a.startBlock(t);
        for(int j=0;j<14;j++){
            t=a.ready+.01;a.advance(t);
            if(i==0&&j==2){
                for(int aspect=0;aspect<=2;aspect++){
                    a.s.aspect=aspect;
                    render(a,L"layout"+nstr(aspect),1280,720,t+.28);
                }
            }
            a.seenTime=.4;Vec v=a.where(.4);
            double x=atan2(v.x,v.z)/RAD,y=asin(v.y)/RAD,k=.00007*a.value();
            a.rawMove(int(round(remainder(x-a.cam.yaw,360.)/k)),int(round((y-a.cam.pitch)/k)),true,t+.37+abs(a.value()-350)*.001);
        }
        t=a.ready+.002;a.advance(t);
    }
    assert(a.s.complete()&&a.page==Results&&a.s.report().best==350);
    render(a,L"shortResult");a.action(MoreData);render(a,L"shortChart");
    a.hover=PlotPoint+1;render(a,L"tooltip");
    a.hover=None;
    a.action(ShowResult);a.action(Extend);assert(a.s.done==10&&a.total()==18&&a.page==Break);
    a.action(Leave);a.action(OpenSettings);a.action(ResetVisual);a.action(BackSettings);
    a.action(FullMode);assert(a.resume()&&a.s.baseline==200&&a.pending(true));
    a.action(Resume);a.action(Begin);a.pause();a.action(OpenSettings);
    assert(a.page==Settings);a.action(Hud+2);a.action(BackSettings);assert(a.page==Pause);
    a.key(VK_ESCAPE);assert(a.page==Arena&&a.locked);a.pause();a.action(Leave);
    Viewport wide(1920,1080,0),narrow(1920,1080,2);
    assert(wide.f==narrow.f&&abs(narrow.sx-4./3)<1e-5);
    cout<<"PASS quick session and extensions, independent saves, preferences, RGB sampling, 3 display projections and UI.\n";
}
void flow(){
    App a;a.testing=true;a.raw=true;
    render(a,L"home");assert(a.at(178,330)==EditSens&&a.at(389,330)==Start);
    a.go(Method);render(a,L"method");a.go(History);render(a,L"empty");
    a.action(Menu);a.action(Start);render(a,L"intro");a.s.seed=1234;a.startBlock(0);assert(a.locked);
    double t=1.16;a.advance(t);a.rawMove(0,0,true,t+.3);assert(a.repeat);
    a.pause();assert(!a.locked);a.startBlock(t);
    for(int i=0;i<8;i++){
        t=a.ready+.001;a.advance(t);
        if(i==0)render(a,L"warm",1280,720,t+.32);
        a.rawMove(int(round(a.s.reachAngle(i)/.021)),6,true,t+.45);
    }
    a.advance(a.ready+.001);assert(a.page==Break);render(a,L"break");
    mt19937 gen(121);
    for(int j=0;j<TOTAL;j++){
        assert(a.page==Break);a.startBlock(t);
        for(int i=0;i<14;++i){
            t=a.ready+.001;a.prevFrame=0;a.advance(t);assert(a.showing&&a.pos==i);
            if(j==1&&i==4)render(a,L"range",1440,810,t+.32);
            double diff=abs(log(a.value()/289.));
            double when=.28+gen()%240/1000.+min(1.,diff)*.25;
            a.seenTime=when;
            Vec v=a.where(when);double goalX=atan2(v.x,v.z)/RAD,goalY=asin(v.y)/RAD;
            double offset=((int)(gen()%201)-100)*(.007+diff*.013);
            a.rawMove(int(round(remainder(goalX-a.cam.yaw+offset,360.)/(.00007*a.value()))),
                      int(round((goalY-a.cam.pitch)/(.00007*a.value()))),true,t+when);
        }
        t=a.ready+.001;a.advance(t);
    }
    assert(a.page==Results&&a.history.size()==1&&a.s.complete());
    render(a,L"result");a.action(MoreData);render(a,L"chart");a.go(History);render(a,L"history");
    a.action(Entry);a.action(Extend);assert(a.page==Break&&a.total()==TOTAL+8);
    a.startBlock(t);a.advance(a.ready+.001);a.advance(a.ready+.55);assert(a.page==Pause&&!a.locked);
    render(a,L"pause");
    a.startBlock(t);
    for(int i=0;i<2;++i){
        t=a.ready+.001;a.advance(t);a.shoot(t+2.25,true);
    }
    assert(a.page==Pause&&!a.locked);
    cout<<"PASS simulated start, raw movement, 8 reaches, all 420 trials, results, history, extra rounds and pause.\n";
}
// Synthetic players have a known peak, variable motor noise, varied movement times,
// fatigue and occasional lapses. Compare schedules with identical random draws.
void benchmark(){
    constexpr int size=720;
    for(int mode=0;mode<3;++mode){
        vector<double> errors;int invalid=0,ambiguous=0;
        for(int i=0;i<size;i++){
            mt19937 gen(i*287u+179u);
            normal_distribution<double> normal(0.,1.);
            auto unit=[&](){return double(gen()%10001)*.0001;};
            int truth=120+int(unit()*560);
            double sigma=.29+.38*unit(),slope=.8+unit()*1.8;
            Session g;g.seed=i+195;g.quick=mode==2;g.classic=mode==0;
            int anchor=rounded(truth*exp((unit()-.5)*(i%2?.93:1.55)));
            if(i%2)g.baseline=anchor;else g.reaches.assign(BASE,anchor);
            g.coarse();
            for(int j=0;j<g.total();j++){
                double scatter=max(.5,1+.11*normal(gen)+.06*j/g.total());
                double d=abs(log(g.plan[j].sens/double(truth)));
                vector<Shot> b;
                for(int l=0;l<PER;l++){
                    double err=hypot(normal(gen),normal(gen))*hypot(sigma,d*slope)*scatter;
                    if(unit()<.035)err+=1.3;
                    int ms=clamp(int(385+80*(l%3)+120*d+normal(gen)*85),105,2100);
                    b.push_back({l%3,ms,err*.65,.65});
                }
                g.commit(b);
            }
            auto z=g.report();
            if(!z.usable){invalid++;continue;}
            if(!z.reliable)ambiguous++;
            errors.push_back(100*abs(z.best/double(truth)-1.));
        }
        sort(errors.begin(),errors.end());
        cout<<"Simulation "<<mode<<"  n="<<size<<"  median absolute % error "<<median(errors)<<"  p90 "<<errors[errors.size()*9/10]<<"  no suggestion "<<invalid<<"  tentative "<<ambiguous<<endl;
    }
}
void proChecks(){
    App a;a.testing=true;a.raw=true;
    auto &b=a.pros;
    assert(profileCount>=500&&b.count()==profileCount);
    map<Str,bool> ids;
    for(auto &profile:roster){
        assert(*profile.name&&*profile.id&&!ids[profile.id]);ids[profile.id]=true;
        assert(profile.dpi>=50&&profile.dpi<=100000&&profile.units>=100&&profile.units<=50000);
        assert(profile.link().find(L"https://")==0);
        assert(Str(profile.id).find_first_not_of(L"abcdefghijklmnopqrstuvwxyz0123456789_-")==Str::npos);
        assert(profile.forDpi(0)==profile.forDpi(profile.dpi));
        for(int dpi:{50,400,800,1234,1600,3200,100000}){
            double exact=profile.edpi()/dpi;int value=profile.forDpi(dpi);
            if(exact<.01-1e-10||exact>5.+1e-10)assert(value==-1);
            else assert(value>=MIN_S&&value<=MAX_S&&abs(exact-value*.001)<=.0005000001);
        }
    }
    render(a,L"home");assert(a.at(624,39)==OpenPros&&a.at(753,39)==OpenSettings);
    a.action(OpenPros);render(a,L"pros");
    assert(a.page==Pros&&a.at(92,184)==ProQuery&&a.at(123,287)==ProRow);
    assert(a.at(814,435)==ProDpi&&a.at(892,606)==ProApply&&a.at(1032,606)==ProCopy);
    assert(a.at(1029,677)==ProSource);
    assert(b.selected()&&b.selected()->edpi()==320);
    a.action(ProRow+1);a.action(ProPreset+1);
    assert(b.selected()->forDpi(b.numericDpi())==550);
    render(a,L"pros-compare");
    a.action(ProQuery);for(auto c:Str(L"tENz"))a.typeChar(c);
    assert(b.count()==1&&Str(b.selected()->name)==L"TenZ");
    a.action(ProApply);assert(a.page==Home&&a.entered()==550&&a.savedSens==550);
    a.action(Start);a.action(Begin);assert(a.s.baseline==550);
    a.pause();a.action(Leave);a.action(OpenPros);
    a.action(ProFilter+2);assert(b.count()==0&&!b.selected());
    render(a,L"pros-empty");a.action(ProApply);assert(a.page==Pros);
    a.action(ProReset);assert(b.count()==profileCount);
    a.action(ProDpi);a.proInsert(L"48");assert(b.numericDpi()<0);
    render(a,L"pros-wrong");assert(a.at(885,602)==None);
    a.action(ProDpi);a.proInsert(L"100000");assert(b.selected()->forDpi(b.numericDpi())==-1);
    a.action(ProClearDpi);assert(!b.numericDpi());
    a.action(ProQuery);a.proInsert(L"kru");assert(b.count()>0);render(a,L"pros-kru");
    a.proKey('A',true,false);a.proInsert(L"Ivy");assert(b.count()==2);
    a.action(ProErase);a.proInsert(L"xanarchy");
    assert(b.count()==1&&b.selected()->sens()==L"0.4325"&&b.selected()->forDpi(0)==433);
    a.action(ProReset);
    int total=0;
    for(int i=1;i<=4;i++){
        a.action(ProFilter+i);total+=b.count();
        for(int j:b.matches)if(i<4)assert(roster[j].dpi==dpiTypes[i]);
    }
    assert(total==profileCount);
    a.action(ProFilter);
    for(int col=0;col<5;col++){
        a.action(ProSort+col);assert(!b.descending&&b.sortBy==col);
        if(col==4)for(int j=1;j<b.count();j++)assert(roster[b.matches[j]].product()>=roster[b.matches[j-1]].product());
        a.action(ProSort+col);assert(b.descending);
        a.action(ProSort+col);assert(b.sortBy==-1);
    }
    a.proKey(VK_END,false,false);assert(b.chosen==profileCount-1);
    b.turn(1);assert(b.chosen==profileCount-1);
    render(a,L"pros-end",770,525);
    a.proKey(VK_HOME,false,false);assert(b.chosen==0&&b.offset==0);
    a.proKey(VK_NEXT,false,false);assert(b.chosen==profileRows);
    a.proKey(VK_UP,false,false);assert(b.chosen==profileRows-1&&b.offset==0);
    a.action(ProReset);a.action(ProApply);assert(a.entered()==400&&a.s.baseline==550);
    cout<<"PASS "<<profileCount<<" profiles, search, filters, homonyms, pages, sorting, DPI conversion, applied sens and retained baseline.\n";
}
int wmain(int argc,wchar_t**argv){
    if(argc==2&&Str(argv[1])==L"--simulation"){benchmark();return 0;}
    assert(initGraphics());tests();checks();manualChecks();flow();modes();proChecks();
    if(argc==2){
        App user;user.testing=true;user.raw=true;
        ifstream file{fs::path(argv[1])};
        assert(Session::read(file,user.s));
        if(user.resume()){
            const int round=user.s.done+1,expected=user.value();
            user.action(EditSens);for(auto c:Str(L"0,35"))user.typeChar(c);
            user.action(Resume);user.action(Begin);
            assert(user.page==Arena&&!user.reference&&user.value()==expected);
            cout<<"PASS read-only resume of saved round "<<round<<" with unchanged schedule.\n";
        }
    }
    shutdownGraphics();return 0;
}
