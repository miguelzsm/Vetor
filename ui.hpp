#pragma once
#include "app.hpp"

void App::button(Draw&d,int act,float x,float y,float w,float h,const Str&label,bool primary,bool arr){
    bool over=hover==act;
    buttons.push_back({box(x,y,w,h),act});
    Col fg=primary?0x191329:INK;
    d.rect(x,y,w,h,primary?(over?0xc5b3ff:PURPLE):(over?0x353440:0x24242f),1,9);
    if(!primary)d.edge(x+.5,y+.5,w-1,h-1,over?0x655c7b:0x393844,1,9);
    d.txt(x+(arr?21:0),y-1,w-(arr?51:0),h,label,h>=50?17:15,fg,650,arr?0:1);
    if(arr)d.arrow(x+w-30+(over?3:0),y+h/2,9,fg,2);
}
void App::nav(Draw&d){
    d.line(0,79.5,W,79.5,EDGE);
    d.symbol(50,27,.82f);
    d.txt(93,20,110,39,L"VETOR",26,INK,700,0,2);
    auto tab=[&](int a,float x,float w,const Str &s,bool selected){
        d.txt(x,0,w,78,s,16,selected?INK:hover==a?PURPLE:MUTED,selected?650:500,1);
        if(selected)d.rect(x+11,77,w-22,3,PURPLE,1,1.5);
        buttons.push_back({box(x,9,w,65),a});
    };
    tab(Menu,235,112,L"Calibração",page==Home);
    tab(Archive,371,91,L"Histórico",page==History||page==Results||page==Insights);
    tab(Info,482,90,L"Método",page==Method);
    tab(OpenPros,589,74,L"Pros",page==Pros);
    tab(OpenSettings,686,108,L"Definições",page==Settings);
    d.disc(937,40,4,raw?MINT:HOT);
    d.txt(951,20,114,39,raw?L"Raw Input":L"Sem rato",14,MUTED,500);
    d.line(1049,28,1049,52,EDGE);
    if(hover==Audio)d.rect(1070,20,40,40,EDGE,1,9);
    d.sound(1090,40,audio,hover==Audio?PURPLE:INK);
    buttons.push_back({box(1070,20,40,40),Audio});
    if(hover==Audio){
        d.rect(987,66,125,32,0x353243,1,6);
        d.txt(987,66,125,32,audio?L"Sem som  [M]":L"Ativar som  [M]",13,INK,550,1);
    }
}
void App::home(Draw&d){
    landscape(d);
    bool active=resume();
    d.ring(100,151,7,PURPLE,1.55);d.disc(100,151,2,PURPLE);
    d.line(90,151,95,151,PURPLE,1.5);d.line(105,151,110,151,PURPLE,1.5);
    d.line(100,141,100,146,PURPLE,1.5);d.line(100,156,100,161,PURPLE,1.5);
    d.txt(121,137,123,28,L"V A L O R A N T",14,PURPLE,650);
    d.rect(245,128,334,42,0x100f1d,.96,10);
    for(int j=0;j<2;j++){
        float x=j?421:249,w=j?154:172;
        bool on=quick==bool(j);
        if(on||hover==FullMode+j)d.rect(x,132,w,34,PURPLE,on?.24:.11,7);
        if(on)d.edge(x+.5,132.5,w-1,33,PURPLE,.62,7);
        d.txt(x,131,w,35,j?L"Rápido · 2–3 min":L"Completo · 7–10 min",14.5,on?INK:MUTED,on?650:500,1);
        buttons.push_back({box(x,128,w,42),FullMode+j});
    }
    d.txt(88,172,610,59,L"Encontra a tua sens",48,INK,700);
    d.txt(91,229,547,28,active?L"Sessão em curso    /    Ronda "+nn(s.done+1)+L" de "+nstr(total())+L"    /    "+stageNames[phase()]:
        quick?Str(L"Teste rápido · Menor precisão por ter menos rondas."):
        Str(L"Descobre qual combina melhor precisão e rapidez."),18,quick&&!active?0xffc18f:0xcecadb);
    d.txt(91,270,115,24,L"Sens atual",16,INK,650);
    d.txt(176,270,201,24,active?L"(novo teste)":L"(opcional)",14,MUTED);
    int v=entered();
    bool bad=v<0&&(!editing||sensInput.size()>=5);
    Col border=bad?HOT:editing?PURPLE:hover==EditSens?0x9a8aba:0x5d5576;
    d.rect(91,303,176,53,0x131221,1,9);
    d.edge(91.5,303.5,175,52,border,1,9,editing?2.f:1.2f);
    buttons.push_back({box(91,303,sensInput.empty()?176:136,53),EditSens});
    if(editing){
        if(caret!=anchor)d.rect(108+11*min(caret,anchor),316,11*abs(caret-anchor),26,0x5c468c,1,2);
        d.line(108+11*caret,317,108+11*caret,341,PURPLE,1.5);
    }
    if(sensInput.empty())d.txt(108,303,147,51,editing?L"Ex. 0,35":L"Automática",17,DIM,450);
    else{
        d.txt(108,303,112,53,sensInput,20,INK,550,0,1);
        buttons.push_back({box(227,303,40,53),ClearSens});
        if(hover==ClearSens)d.disc(246,329,13,0x38334a);
        d.line(241,324,251,334,MUTED,1.7);d.line(241,334,251,324,MUTED,1.7);
    }
    if(!active){
        button(d,Start,281,303,231,53,L"Iniciar calibração",true,true);
    }else{
        button(d,Again,280,303,127,53,L"Novo teste");
        button(d,Resume,420,303,144,53,L"Retomar",true,true);
    }
    Str hint=bad?L"Usa entre 0,010 e 5,000, com até três casas decimais.":
        hover==ClearSens?L"Limpar e voltar à calibração automática.":
        active&&quick?L"Novo teste rápido com menor precisão. Retomar mantém o original.":
        active?L"Retomar mantém a configuração da sessão em curso.":
        v>0?L"Começas com a tua sens e depois testas valores próximos.":
        L"Indica a sens do VALORANT ou deixa em branco para a estimar.";
    d.txt(91,368,535,28,hint,15,bad?HOT:MUTED);
    d.txt(50,457,500,40,L"Testes de pontaria",24,INK,650);
    d.txt(565,461,545,36,(active?Str(L"Novo teste    /    "):Str())+nstr(quick?10:TOTAL)+L" rondas    /    12 alvos por ronda",15,DIM,500,2);
    Str line1[]={L"Acerta em alvos pequenos que",L"Muda de alvo com um movimento",L"Segue o movimento lateral do"};
    Str line2[]={L"aparecem perto da mira.",L"rápido e preciso.",L"alvo e dispara uma vez."};
    for(int k=0;k<3;k++){
        float x=50+359*k;
        d.rect(x,514,342,172,PANEL,1,13);d.edge(x+.5,514.5,341,171,EDGE,1,13);
        diagram(d,x+22,531,k);
        d.txt(x+263,528,56,19,nn(k+1),14,DIM,600,2,1);
        d.txt(x+23,591,299,33,exercise[k],20,INK,650);
        d.txt(x+23,628,304,22,line1[k],15.5,MUTED);
        d.txt(x+23,649,304,22,line2[k],15.5,MUTED);
    }
    d.mouse(60,714,DIM);d.txt(81,699,950,29,L"Mantém o mesmo DPI e o mesmo perfil do rato que usas no jogo.",14,DIM);
    d.txt(803,699,306,29,(prefs.aspect==0?L"103°   /   ":L"")+aspects[prefs.aspect]+L"   /   SEM ZOOM",13,DIM,400,2,1);
}
void App::method(Draw&d){
    d.txt(50,108,1000,60,L"Como funciona o teste",36,INK,700);
    d.txt(50,172,1050,31,L"Completo · 30 rondas.  Rápido · 10 rondas e menor precisão. Os valores ficam ocultos durante as rondas.",17,MUTED);
    Str names[]={L"Ponto de partida",L"Exploração",L"Afinação",L"Confirmação"};
    Str details[]={L"8 alvos",L"10 ou 3 rondas",L"12 ou 3 rondas",L"8 ou 4 rondas"};
    Str desc1[]={L"Se indicares a tua sens, aqueces com esse valor e ele entra no teste.",L"No completo testas cinco valores duas vezes. No rápido testas três uma vez.",L"O modelo estima a pontuação e a incerteza de cada sens. Se duas forem",L"Os finalistas disputam quatro pares de rondas no completo e dois no rápido."};
    Str desc2[]={L"Se deixares o campo vazio, estimamos a sens com oito movimentos.",L"Os dois primeiros disparos de cada ronda servem de adaptação.",L"promissoras, pode repeti-las e experimentar um valor intermédio.",L"Só os disparos da confirmação contam para escolher o vencedor."};
    for(int k=0;k<4;k++){
        float y=232+k*83;
        d.line(50,y+70,1110,y+70,EDGE);
        d.txt(50,y,44,55,nn(k+1),18,PURPLE,600,0,1);
        d.txt(102,y,225,27,names[k],18,INK,650);d.txt(102,y+27,211,24,details[k],15,DIM);
        d.txt(343,y,755,26,desc1[k],16,MUTED);d.txt(343,y+26,760,26,desc2[k],16,MUTED);
    }
    d.rect(50,579,1060,125,PANEL,1,12);
    d.txt(73,591,965,29,L"Como se calcula a pontuação",17,INK,650);
    d.txt(73,626,1010,21,L"Acertar vale 62% e a proximidade ao centro vale até 38%. Quanto mais demoras, menos pontos recebes.",15,MUTED);
    d.txt(73,648,1010,21,L"Um clique antes de 100 ms ou a partir de 2,2 s vale zero. O resultado depende do teu desempenho nesta sessão.",15,MUTED);
    d.txt(73,670,1010,21,L"Usamos Raw Input e 0,07° por unidade de movimento, multiplicados pela sensibilidade. Os dados ficam neste PC.",15,MUTED);
}
void App::archive(Draw&d){
    d.txt(50,109,900,59,L"Histórico",37,INK,700);
    d.txt(50,172,1040,28,L"As tuas sessões concluídas neste PC. Compara os resultados apenas se usaste o mesmo DPI.",17,MUTED);
    if(history.empty()){
        d.rect(50,236,1060,449,PANEL,1,16);diagram(d,443,318,1);
        d.middle(432,L"Ainda não há resultados",27,INK,650);
        d.middle(479,L"Termina uma calibração para veres aqui a tua sensibilidade.",17,MUTED);
        button(d,resume()?Resume:Start,464,533,232,52,resume()?L"Continuar teste":L"Iniciar calibração",true,true);return;
    }
    Str titles[]={L"Data",L"Sensibilidade",L"Acertos",L"Tempo mediano",L"Rondas"};
    int x[]={71,347,550,705,930};
    for(int j=0;j<5;j++)d.txt(x[j],222,200,30,titles[j],15,DIM,600);
    for(int j=0;j<6&&j+pageNumber*6<int(history.size());j++){
        int id=j+pageNumber*6;
        auto& v=history[id];auto z=v.data.report();
        float y=264+63*j;
        d.rect(50,y,1060,56,hover==Entry+id?0x292638:PANEL,1,8);buttons.push_back({box(50,y,1060,56),Entry+id});
        d.txt(x[0],y,255,56,niceDate(v.name),16,INK,500);
        d.txt(x[1],y,200,56,z.usable?sensText(z.best):L"Inconclusivo",18,PURPLE,650);
        d.txt(x[2],y,140,56,percent(z.a.rate()),16,INK,500);
        d.txt(x[3],y,185,56,msec(z.a.ms()),16,INK,500);
        d.txt(x[4]-6,y,140,56,nstr(v.data.done)+(v.data.quick?L" · Rápido":L""),15,v.data.quick?0xffc18f:INK,500);
        d.arrow(1073,y+28,7,PURPLE);
    }
    if(history.size()>6){
        d.txt(50,655,400,40,L"Página "+nstr(pageNumber+1)+L" de "+nstr((int(history.size())+5)/6),15,DIM);
        if(pageNumber>0)button(d,Previous,870,655,115,40,L"Anterior");
        if((pageNumber+1)*6<int(history.size()))button(d,Next,995,655,115,40,L"Seguinte");
    }
}
void App::insights(Draw&d){
    const Session& game=history.at(selected).data;
    auto rep=game.report();int end=game.last();
    auto vals=game.ranking(0,end);sort(vals.begin(),vals.end());
    ResponseCurve model(game.plan,end,game.baseline!=0);
    auto label=game.quick?L"Rápido · Menor precisão":game.classic?L"Completo · Versão anterior":L"Completo";
    d.txt(50,101,721,51,L"Sensibilidades testadas",32,INK,700);
    button(d,ShowResult,891,105,219,43,L"Voltar ao resultado");
    d.txt(51,157,1034,29,Str(label)+L"    /    "+aspects[game.aspect]+L"    /    "+nstr(game.done*PER)+L" disparos pontuados",16,MUTED);
    d.rect(50,205,644,395,PANEL,1,13);
    d.txt(74,219,550,36,L"Exploração e afinação",21,INK,650);
    float x0=109,x1=653,y0=286,y1=493;
    double lo=log(double(vals.front())),hi=log(double(vals.back()));
    auto X=[&](int v){return x0+(x1-x0)*float((log(double(v))-lo)/(hi-lo));};
    auto Y=[&](double v){return y1-(y1-y0)*float(clamp(v,0.,100.)/100);};
    for(int j=0;j<=4;j++){
        float y=Y(25*j);d.line(x0,y,x1,y,EDGE);
        d.txt(62,y-13,35,26,nstr(25*j),13,DIM,500,2,1);
        double t=j/4.;float x=x0+(x1-x0)*float(t);
        d.txt(x-38,y1+12,76,25,sensText(rounded(exp(lo+(hi-lo)*t))),14,MUTED,500,1,1);
    }
    if(!game.classic){
        float px=0,py=0;
        for(int i=0;i<=300;i++){
            float t=i/300.f,x=x0+(x1-x0)*t;
            auto f=model.predict(exp(lo+(hi-lo)*t));
            d.line(x,Y(f.score+f.sd),x,Y(f.score-f.sd),PURPLE,1.95,.18);
            if(i)d.line(px,py,x,Y(f.score),PURPLE,2.1);
            px=x;py=Y(f.score);
        }
    }
    float tx=0,ty=0;int selectedSens=0,id=PlotPoint;
    for(int v:vals){
        auto stats=game.measure(v,0,end);
        float x=X(v),y=Y(stats.value());
        d.disc(x,y,5,BACK);d.ring(x,y,5,WHITE,2);
        if(v==rep.best||v==rep.other)d.ring(x,y,10,MINT,1.5);
        buttons.push_back({box(x-9,y-9,18,18),id});
        if(id++==hover){tx=x;ty=y;selectedSens=v;}
    }
    if(selectedSens){
        auto stats=game.measure(selectedSens,0,end);
        float left=clamp(tx-99,67.f,477.f),top=ty>357?ty-79:ty+16;
        d.rect(left,top,199,62,0x100f19,.98,8);d.edge(left,top,199,62,PURPLE,.7,8);
        d.txt(left,top+5,199,26,sensText(selectedSens)+L"   ·   "+number(stats.value())+L" pontos",16,INK,650,1);
        d.txt(left,top+31,199,25,percent(stats.rate())+L"   /   "+msec(stats.ms())+L"   /   "+nstr(stats.count)+L" tiros",14,MUTED,500,1);
    }
    d.ring(81,565,4,WHITE,1.5);d.txt(95,551,154,28,L"Média real",14,MUTED);
    d.ring(223,565,7,MINT,1.5);d.txt(237,551,119,28,L"Finalista",14,MUTED);
    if(!game.classic){
        d.rect(365,557,28,16,PURPLE,.2);d.line(365,565,393,565,PURPLE,2);
        d.txt(406,551,274,28,L"Estimativa e incerteza do modelo",14,MUTED);
    }
    d.rect(713,205,397,395,PANEL,1,13);
    d.txt(736,219,353,36,L"Confirmação",21,INK,650);
    d.txt(736,264,355,33,sensText(rep.best)+L"    vs    "+sensText(rep.other),22,PURPLE,650);
    d.txt(736,311,355,31,L"Vantagem média do primeiro valor",16,MUTED);
    d.txt(736,341,355,43,number(rep.gap,2)+L" pontos",26,INK,650);
    d.txt(736,396,355,26,L"Venceu "+nstr(rep.wins)+L" de "+nstr(rep.pairs)+L" pares de rondas.",16,INK);
    for(int j=0;j<rep.pairs;j++){
        auto &a=game.plan[end+2*j],&b=game.plan[end+2*j+1];
        double v=(a.value()-b.value())*(a.sens==rep.best?1:-1);
        float step=348.f/rep.pairs;d.rect(736+step*j,449,step-5,10,abs(v)<1e-8?DIM:v>0?MINT:HOT,1,3);
    }
    d.txt(736,469,354,30,L"Verde para vitórias, coral para derrotas.",14,MUTED);
    d.line(736,517,1086,517,EDGE);
    d.txt(736,530,360,27,L"Cada finalista enfrentou os mesmos",15,MUTED);
    d.txt(736,553,360,27,nstr(rep.a.count)+L" alvos, por ordem baralhada.",15,MUTED);
    d.txt(50,622,1056,29,L"Passa o rato pelos círculos para ver os resultados de cada sens. O eixo horizontal usa uma escala logarítmica.",16,MUTED);
    d.txt(50,656,1056,29,L"Só a comparação final decide o resultado. Uma margem pequena pode desaparecer se repetires o teste.",16,MUTED);
}
void App::result(Draw&d){
    auto &v=history.at(selected);Report z=v.data.report();
    bool canMore=!pending(v.data.quick)&&v.data.done<v.data.maximum();
    d.txt(50,99,866,54,v.data.quick?L"Teste rápido · Menor precisão":L"Resultado da calibração",32,INK,700);
    d.txt(756,108,353,42,niceDate(v.name),15,MUTED,550,2);
    d.grad(50,173,437,268,0x2a2241,0x1e1a2c,false,1,1,14);
    d.edge(50,173,437,268,0x47385f,1,14);
    d.txt(77,196,370,26,z.usable?L"SENSIBILIDADE  ·  VALORANT":L"SEM RECOMENDAÇÃO",14,PURPLE,650);
    d.txt(74,222,377,88,z.usable?sensText(z.best):L"—",68,INK,700);
    if(z.usable){
        button(d,CopySens,313,248,142,46,L"Copiar valor",true);
        if(v.data.baseline){
            int base=v.data.baseline;
            Str delta=z.best==base?L"Sem alteração":(z.best>base?L"+":L"")+number(100.*(z.best-base)/base)+L"%";
            d.txt(77,319,396,28,L"Sens inicial    "+sensText(base)+L"     /     "+delta,17,PURPLE,600);
            d.txt(77,356,398,28,L"Usa o valor na sensibilidade de mira do jogo.",16,INK,500);
        }else{
            d.txt(77,329,396,28,L"No VALORANT, abre as definições gerais",17,INK,500);
            d.txt(77,356,398,28,L"e usa este valor na sensibilidade de mira.",17,INK,500);
        }
        d.txt(77,398,392,25,L"Mantém o mesmo DPI. Valor para tiro sem zoom.",14,MUTED);
    }else{
        d.txt(77,325,403,28,L"Houve poucos acertos para recomendar",17,MUTED);
        d.txt(77,352,395,28,L"um valor. Repete o teste com mais calma.",17,MUTED);
    }
    d.rect(507,173,603,268,PANEL,1,14);
    d.txt(533,191,539,34,L"Comparação final",21,INK,650);
    d.txt(845,191,240,34,nstr(z.a.count*2)+L" disparos",15,MUTED,500,2);
    int xs[]={533,655,780,958};
    Str names[]={L"Sens",L"Acertos",L"Mediana¹",L"Pontos"};
    for(int i=0;i<4;i++)d.txt(xs[i],237,138,26,names[i],15,MUTED);
    for(int j=0;j<2;j++){
        Stats st=j?z.b:z.a;
        float y=270+j*47;
        d.line(533,y,1084,y,EDGE);
        Col c=j||!z.usable?INK:PURPLE;
        d.txt(xs[0],y,120,47,sensText(j?z.other:z.best),18,c,650);
        d.txt(xs[1],y,115,47,percent(st.rate()),17,c,600);
        d.txt(xs[2],y,158,47,msec(st.ms()),17,c,600);
        d.txt(xs[3],y,142,47,number(st.value()),17,c,600);
    }
    d.txt(533,377,536,23,L"¹ Tempo até ao clique nos disparos certeiros.",14,DIM);
    d.txt(533,400,536,23,L"A pontuação combina acerto, distância ao centro e rapidez.",14,DIM);
    Str verdict=!z.usable?L"Dados insuficientes":z.boundary?L"No limite do intervalo":z.reliable?L"Vantagem consistente":z.gap<2.5?L"Resultados muito próximos":L"Vantagem por confirmar";
    Str comment=!z.usable?L"Foca-te em acertar no alvo e faz um único clique por tentativa.":z.boundary?L"O melhor valor foi um dos extremos testados. Repete a calibração para confirmar.":
        z.reliable?L"O primeiro valor ganhou "+nstr(z.wins)+L" de "+nstr(z.pairs)+L" pares de rondas. Experimenta-o no campo de treino.":
        L"A diferença é pequena ou varia entre rondas. "+(canMore?Str(L"Faz mais oito para confirmar."):Str(L"Confirma no campo de treino."));
    if(v.data.quick&&z.usable){
        verdict=z.boundary?L"Estimativa rápida no limite do intervalo":L"Estimativa rápida";
        comment=L"Menos rondas reduzem a precisão. Confirma o valor com o teste completo antes de mudares a tua sens.";
    }
    d.txt(50,455,1060,33,verdict,20,z.reliable?MINT:PURPLE,650);
    d.txt(50,491,1050,27,comment,16,MUTED);
    for(int k=0;k<3;k++){
        float x=50+359*k;
        d.rect(x,537,342,81,PANEL,1,10);
        d.txt(x+18,546,307,25,exercise[k]+L"   /   "+sensText(z.best),15,MUTED);
        d.txt(x+18,572,299,33,percent(z.detail[k].rate())+L"    ·    "+msec(z.detail[k].ms()),20,INK,650);
    }
    button(d,Export,50,647,158,47,L"Exportar CSV");
    button(d,MoreData,221,647,163,47,L"Ver análise");
    if(canMore&&z.usable)button(d,Extend,652,647,236,47,L"Confirmar  +8 rondas");
    button(d,resume()?Resume:Again,902,647,208,47,resume()?L"Continuar teste":L"Nova calibração",true,true);
    if(ioFailed)d.txt(50,696,600,30,L"Falha ao guardar. Exporta os dados em CSV.",14,HOT);
}

