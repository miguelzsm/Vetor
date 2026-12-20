#pragma once
#include "graphics.hpp"

// A vector landscape in the banner's local coordinates (1060 x 322).
void landscape(Draw &d){
    auto r=d.r;
    D2D1_MATRIX_3X2_F m;r->GetTransform(&m);
    r->SetTransform(Matrix3x2F::Translation(50,108)*m);
    d.grad(0,0,1060,322,0x211c35,0x191724,false,1,1,16);
    ID2D1RoundedRectangleGeometry *mask=nullptr;
    ID2D1Layer *layer=nullptr;
    if(FAILED(factory->CreateRoundedRectangleGeometry(RoundedRect(box(0,0,1060,322),16,16),&mask))||
        FAILED(r->CreateLayer(&layer))){drop(mask);r->SetTransform(m);return;}
    r->PushLayer(LayerParameters(InfiniteRect(),mask),layer);
    d.grad(268,0,792,226,0x28204d,0xaf82ff);
    d.grad(268,191,792,78,0xad83fb,0xffb7a9);
    d.halo(808,178,325,249,0xc69cff,.84);
    d.halo(806,201,220,172,0xff9f94,.67);
    mt19937 rng(713);
    auto rnd=[&](int n){return float(rng()%n);};
    for(int i=0;i<180;i++){
        float x=365+rnd(700),y=rnd(158);
        d.disc(x,y,.23f+rnd(11)*.057f,0xf5ebff,.21+rnd(60)/100);
    }
    for(Pt p: {Pt{604,59},Pt{936,32},Pt{694,97},Pt{859,49},Pt{985,98}}){
        d.plus(p.x,p.y,2.4,WHITE,.92,.78);d.halo(p.x,p.y,10,10,0xcda6ff,.7);
    }
    // Sun and high cloud layers.
    d.halo(808,147,141,141,0xffdbc9,.7);
    d.disc(808,147,85,0xffe6d3);
    for(int i=0;i<16;++i){
        float y=i*7.f+105.f;
        float half=sqrtf(max(0.f,85*85-(y-147)*(y-147)));
        d.line(808-half,y,808+half,y,0xff9a87,7,.035f*i);
    }
    for(int i=0;i<19;++i){
        float x=485+rnd(590),y=81+rnd(107),w=30+rnd(157);
        d.poly({{x,y},{x+w*.82f,y-2},{x+w*.52f,y+2},{x+w,y+2},{x-w*.25f,y+4}},0xffcaba,.12f+rnd(14)*.01f);
    }
    d.line(622,91,755,91,0xffdfd2,1.3,.57);d.line(845,130,980,130,0xfac7d3,1.3,.7);
    // Distant ridges with angular, lit faces.
    d.poly({{360,245},{360,104},{555,130},{600,171},{677,114},{690,116},{730,168},{743,164},{767,183},
            {809,203},{882,147},{890,149},{948,112},{1060,127},{1060,246}},0x9b6fc6);
    d.poly({{677,114},{690,116},{730,168},{743,164},{767,183},{805,201},{724,183},{687,142}},0xe9a4c9);
    d.poly({{886,148},{830,192},{901,168},{939,117}},0xffb7be,.74);
    d.poly({{436,200},{535,133},{607,181},{656,154},{684,157},{709,186},{754,193},{799,216},{878,176},
            {900,182},{943,149},{982,171},{1060,126},{1060,245},{433,245}},0x7355a6);
    d.poly({{684,157},{741,185},{756,181},{787,207},{838,220},{723,201}},0xc088d4);
    d.poly({{878,176},{810,215},{918,186}},0xba87d4);
    d.grad(495,177,565,65,0xee98c0,0xfbb7c0,false,0,.98);
    // Layered city at the water's edge.
    for(int i=0;i<94;i++){
        float x=500+rnd(560),w=4+rnd(14),h=7+rnd(25)+abs(x-807)*.12f;
        d.rect(x,243-h,w,h,0x60418c,.48);
        if(i%3==0)d.line(x,243-h,x,228-h,0x8762a4,1);
        d.rect(x+1,245-h,w-2,1,0xf8a3bc,.58);
    }
    d.grad(444,202,616,40,0xffb4af,0xffc5b5,false,0,.6);
    d.grad(424,240,636,82,0xdf9ac9,0x6249a5);
    d.halo(809,242,80,113,0xffc8ae,.96);
    for(int i=0;i<240;i++){
        float x=514+rnd(563),y=240+rnd(83);
        d.line(x,y,x+2+rnd(65),y,i%3==0?0xffd0c0:0x49367c,.38f+rnd(11)*.1f,.13f+rnd(22)*.01f);
    }
    for(int i=0;i<32;++i){
        float x=785+rnd(42),y=239+rnd(82);
        d.line(x,y,x+4+rnd(26),y,0xffdbb1,1,.6);
    }
    auto spire=[&](float x,float y,float a,int side,Col dark,Col light){
        auto p=[&](float i,float j){return Pt{x+i*a*side,y+j*a};};
        d.poly({p(-30,0),p(-30,-115),p(-9,-153),p(6,-153),p(9,0)},dark);
        d.poly({p(6,-153),p(22,-128),p(22,-59),p(15,-48),p(16,0),p(9,0)},light);
        d.poly({p(-30,-115),p(-9,-153),p(6,-153),p(-12,-114)},light,.56);
        d.poly({p(-27,-36),p(-27,-100),p(-15,-107),p(-15,-64)},0x0d0c22,.6);
        for(int i=0;i<5;i++){
            auto u=p(13,-113+i*6),v=p(20,-110+i*6);
            d.line(u.x,u.y,v.x,v.y,0xf0acda,1,.65);
        }
        auto t=p(-5,-153);d.line(t.x,t.y,t.x,t.y-31*a,dark,max(1.f,a*1.3f));
        d.disc(t.x,t.y-31*a,1.2f,0xffbba2);
        t=p(-11,-139);d.line(t.x,t.y,t.x,t.y-21*a,dark,max(1.f,a*2.f));
        t=p(7,-147);d.line(t.x,t.y,t.x+side*2*a,t.y+60*a,0xf9a8d7,1.35*a,.79);
    };
    spire(676,230,.65,1,0x4c357e,0x9b62b2);
    spire(908,240,.48,-1,0x57418d,0xb67fc3);
    spire(958,235,1.1,-1,0x35265f,0x79509c);
    spire(610,237,1.23,1,0x372b69,0x7d57a3);
    d.poly({{510,165},{639,191},{645,216},{696,219},{705,229},{750,231},{771,243},{537,250}},0x46306c);
    d.poly({{1048,187},{926,212},{919,231},{892,234},{881,242},{853,245},{1060,247}},0x402967);
    // Hanging prism and fine rangefinder markings.
    d.poly({{808,99},{842,139},{808,157},{774,139}},0x503576);
    d.poly({{808,99},{808,157},{774,139}},0x9270ed);
    d.poly({{808,99},{824,136},{808,157}},0x6a48ad);
    d.poly({{774,144},{808,162},{808,190}},0x6044a4);
    d.poly({{842,144},{808,162},{808,190}},0x2d1f58);
    d.poly({{808,119},{818,137},{808,147},{798,137}},0xffded8);
    d.line(808,195,808,234,0xffdbb3,1.6f);d.halo(808,230,20,20,0xffddbe,.95);
    d.ring(808,142,111,0xfce6ff,.9,.42);
    d.ring(808,142,116,0xffedfc,.7,.25);
    for(int i=0;i<72;++i){
        float a=i*5*RAD,u=cosf(a),v=sinf(a),len=i%18==0?23:i%3==0?6:2;
        d.line(808+u*(118-len),142+v*(118-len),808+u*119,142+v*119,WHITE,i%18==0?1.6f:1.f,i%18==0?.97f:.52f);
    }
    for(int i:{-1,1})for(int j:{-1,1}){
        float x=808+i*69,y=142+j*69;
        d.line(x,y,x-13*i,y,WHITE,1.3,.85);d.line(x,y,x,y-13*j,WHITE,1.3,.85);
    }
    // Fractured foreground, structural rails and signal lights.
    d.poly({{400,150},{571,178},{627,240},{653,241},{717,274},{727,301},{803,322},{398,322}},0x241d43);
    d.poly({{599,227},{663,240},{720,276},{669,262}},0x7352a3);
    d.poly({{1060,106},{1015,133},{996,196},{966,215},{958,248},{908,263},{881,291},{808,322},{1060,322}},0x251d44);
    d.poly({{1060,192},{999,209},{959,248},{908,263},{888,290},{964,264}},0x594085);
    d.poly({{1060,211},{1012,226},{990,262},{923,288},{895,322},{1060,322}},0x17142c);
    for(int i=0;i<8;i++){
        float x=952+i*14.f,y=266-i*5.f;
        d.line(x,y,x,y-14,0x201931,2);
        d.line(x-1,y-12,x+14,y-17,0x201931,2);
        if(i%3==0){d.line(x,y-14,x,y-22,0xffabac,2);d.halo(x,y-18,8,12,0xff88a3,.57);}
    }
    d.poly({{510,245},{555,224},{647,265},{678,305},{754,322},{485,322}},0x18152c);
    d.grad(0,0,346,322,0x1d192d,0x1d192e,true);
    d.grad(346,0,351,322,0x1d192e,0x1d192e,true,1,0);
    d.grad(306,0,285,322,0x1d192e,0x1d192e,true,1,0);
    r->PopLayer();drop(layer);drop(mask);
    d.edge(.5,.5,1059,321,0xbaa4ff,.19,16);
    r->SetTransform(m);
}

void diagram(Draw &d,float x,float y,int k){
    for(int i=0;i<18;i++)for(int j=0;j<5;j++)d.disc(x+5+i*15,y+j*13,.85,0xb2a1e5,.24);
    Col c=PURPLE;float a=x+26,b=x+245,cy=y+28;
    if(k==0){
        d.ring(a+63,cy,20,c,1,.34);d.ring(a+63,cy,12,c,1.5,.67);d.plus(a+63,cy,5,c,1.6);
        for(float t=0;t<1;t+=.075f){
            auto p=[&](float f){return Pt{a+81+f*72,cy-14*sinf(f*3.14f)};};
            Pt q=p(t),z=p(t+.04f);d.line(q.x,q.y,z.x,z.y,c,1.5);
        }
        d.ring(a+166,cy,24,c,1.3,.54);d.ring(a+166,cy,16,c,1.35);d.disc(a+166,cy,8,c);
        d.plus(a+166,cy,3,0x34234a,1.4);
    }else if(k==1){
        d.ring(a,cy+18,7,c,1.35,.72);d.plus(a,cy+18,3,c);
        d.poly({{a+7,cy+17},{b-12,cy-16},{b-12,cy-12}},PURPLE,.88);
        d.line(a+71,cy+17,b-41,cy-2,c,1,.5);d.line(a+29,cy+5,b-75,cy-15,c,1,.4);
        d.ring(b,cy-15,17,c,1.2,.52);d.ring(b,cy-15,11,c,1.5);d.disc(b,cy-15,5.5,c);
    }else{
        for(int i=0;i<220;i++){
            auto p=[&](int j){return cy+16.f*cosf(j*.038f);};
            d.line(a+i,p(i),a+i+1,p(i+1),c,1.6,i<152?.9f:i%9<5?.45f:.01f);
        }
        for(int i:{82,107,130,152}){
            float v=cy+16.f*cosf(i*.038f);
            d.disc(a+i,v,8,i==152?c:PANEL);d.ring(a+i,v,8,c,1.5,i==152?1:(i-66)*.009);
            if(i==152)d.ring(a+i,v,15,c,1.25,.78);
        }
        d.disc(a,cy+16,3,c); d.arrow(b+1,cy-8,5,c,1.5);
    }
}

