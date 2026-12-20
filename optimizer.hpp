#pragma once
// Included inside aim after Block. Small, offline Gaussian process over log sensitivity.
// One observation per completed block, not one independent vote per click.
struct ResponseCurve {
    struct Forecast { double score,sd; };
    int n;
    double level=0, amplitude=0, length=0;
    array<double,LAST> x{},w{};
    double L[LAST][LAST]{};
    double kernel(double a,double b)const{
        double d=(a-b)/length;
        return amplitude*amplitude*exp(-.5*d*d);
    }
    ResponseCurve(const vector<Block>&blocks,int used,bool manual):n(used){
        assert(n>0&&n<=LAST);
        length=manual?.195:.265;
        vector<double> obs,noise;
        for(int i=0;i<n;++i){
            auto& b=blocks[i];double m=b.value(),ss=0;
            x[i]=log(double(b.sens));obs.push_back(m);
            for(auto &shot:b.shots)ss+=pow(shot.score()-m,2);
            // Variance of the block mean, plus an allowance for adaptation.
            noise.push_back(4.+ss/(PER*(PER-1)));
        }
        level=mean(obs);double ss=0;
        for(double y:obs)ss+=pow(y-level,2);
        amplitude=clamp(sqrt(ss/n)*1.25,5.,24.);
        // Cholesky solve. Blocks sharing the same scenario also share a nuisance effect.
        for(int i=0;i<n;++i){
            for(int j=0;j<=i;++j){
                double k=kernel(x[i],x[j])+(i==j?noise[i]:0)+(blocks[i].pattern==blocks[j].pattern?6.25:0.);
                for(int l=0;l<j;++l)k-=L[i][l]*L[j][l];
                L[i][j]=(i==j?sqrt(max(k,1e-8)):k/L[j][j]);
            }
            double a=obs[i]-level;
            for(int j=0;j<i;++j)a-=L[i][j]*w[j];
            w[i]=a/L[i][i];
        }
    }
    Forecast predict(double s)const{
        double meanValue=level,variance=amplitude*amplitude;
        double v[LAST]{};
        for(int i=0;i<n;++i){
            double a=kernel(log(s),x[i]);
            for(int j=0;j<i;++j)a-=L[i][j]*v[j];
            v[i]=a/L[i][i];
            meanValue+=v[i]*w[i];variance-=v[i]*v[i];
        }
        return {meanValue,sqrt(max(.0,variance))};
    }
    double priority(int s)const{
        auto f=predict(s);return f.score+.85*f.sd;
    }
    void sortByMean(vector<int>& values)const{
        stable_sort(values.begin(),values.end(),[&](int a,int b){return predict(a).score>predict(b).score;});
    }
    // When the runner-up remains plausible, repeat it and test between the two.
    // Otherwise search on either side or beyond a strong boundary result.
    vector<int> propose(vector<int> ranked,bool fine,bool quick)const{
        sortByMean(ranked);
        int a=ranked[0],b=ranked[1];
        auto A=predict(a),B=predict(b);
        int lo=*min_element(ranked.begin(),ranked.end()),hi=*max_element(ranked.begin(),ranked.end());
        double d=abs(log(double(a)/b));
        double span=fine?.079:quick?.165:.152;
        bool uncertain=A.score-B.score<.86*hypot(A.sd,B.sd);
        auto pick=[&](int direction,double step){
            int best=a;double merit=-1e9;
            for(int j=-4;j<=4;++j){
                int c=rounded(a*exp(direction*step*(1+j*.075)));
                if(c==a)continue;
                double v=priority(c)-.055*j*j;
                if(v>merit){merit=v;best=c;}
            }
            return best;
        };
        vector<int> options{a};
        auto offer=[&](int c){
            if(options.size()>=3||c<MIN_S||c>MAX_S)return;
            for(int v:options)if(v==c||abs(log(double(c)/v))<.035)return;
            options.push_back(c);
        };
        if(uncertain&&d>.10&&d<.53){
            offer(b);
            offer(rounded(sqrt(double(a)*b)));
        }else if(a==lo||a==hi){
            int sign=a==lo?-1:1;
            double step=fine?log(1.115):log(1.26);
            offer(rounded(a*exp(sign*step)));offer(rounded(a*exp(sign*2*step)));
        }else{
            int left=pick(-1,span),right=pick(1,span);
            offer(left);offer(right);
        }
        for(int j=1;j<=12&&options.size()<3;j++){
            offer(rounded(a*exp(-span*j)));offer(rounded(a*exp(span*j)));
        }
        assert(options.size()==3);
        return options;
    }
};

