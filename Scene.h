#pragma once
#include "Pigeon.h"
struct Scene {
    static constexpr int count=9;
    inline static constexpr const char* names[]={"Concrete","Grain","Wind","Fill","Bloom",
        "Conveyor","Pigeons","Wings","Echo"};
    inline static constexpr std::array<double,count> defaults={.63,.65,.56,.27,.68,.26,.81,.69,.78};
    Space walls;
    double automatic=1;
    struct Bird {
        double next,base,pan,phase=0,flight=0;
        void sing(double t,double fs,double n,double m,double launch,double& l,double& r,
                  double coo,double wings) {
            double u=t-next;
            if(u>2.65) { next=t+5.8+3.6*n; u=-1; }
            double fly=t-launch;
            if(fly>=0 && fly<3.6) {
                double d=fly/3.6;
                double pulses=std::pow(.5+.5*std::cos(tau*(9*fly-0.58*fly*fly)),3);
                double flap=wings*std::min(1.,fly*14)*(1-d)*pulses*(.53*n+.13*m);
                double x=pan*(1-2*d);
                l+=flap*(1-x); r+=flap*(1+x);
                return;
            }
            if(u<0 || (fly>=0 && fly<8)) return;
            // Unequal syllables. A long rising coo with a rough, quieter answer.
            double q=std::fmod(u,1.34);
            int k=q<.24?0:q<.92?1:2;
            double v=k==0?q/.24:k==1?(q-.24)/.68:(q-.92)/.42;
            double env=std::sin(.5*tau*v);
            double f=base*(k==0?.93:k==1?1.09:.89)*(1+.054*env-.062*v+.008*std::sin(35*t));
            phase=std::fmod(phase+tau*f/fs,tau);
            double trill=.85+.15*std::sin(tau*24*t);
            double sound=coo*(k==1?.44:.24)*env*env*trill*
                (pigeonTone(phase,1,n));
            l+=sound*(1-pan); r+=sound*(1+pan);
        }
    };
    Bird birds[3]={{1.3,338,-.62},{3.1,291,.47},{7.4,371,.18}};
    double launch=14,grain=0,scatter=0,wind=0,gust=0,belt=0,rotor=0;
    void step(double t,double fs,const auto& p,double n) {
        gust=.5+.31*std::sin(.47*t)+.18*std::sin(t*.72);
        if(t>launch+16) launch=t+17+11*n;
        if(n>1-(3+275*p[1]*p[1]*gust)/fs) {
            grain=1;
            scatter=std::sin(7421*t);
        }
        grain-=grain*370/fs;
        wind+=(n-wind)*1400/fs;
        belt+=tau*1.12/fs;
        rotor+=tau*(56+.34*std::sin(.52*t))/fs;
    }
    void voice(auto& v,const auto& p,double t,double n,double& l,double& r) {
        double a=v.phase,b=v.companion;
        double breath=.53+.44*std::sin(t*.38+v.drift*6);
        double tube=.55*std::sin(a)+.21*std::sin(2*b)+.16*std::sin(3*a);
        double whistle=.29*std::sin(b)+.14*std::sin(5*b+.3*std::sin(a));
        double mass=1-.79*p[3];
        double x=v.amp*(p[0]*(.4+.54*breath)*tube+
            p[2]*mass*gust*whistle+p[1]*grain*(.23*std::sin(a*6)+.06*n));
        l+=x*(1-v.pan); r+=x*(1+v.pan);
    }
    void environment(const auto& p,double fs,double t,double,double n,double m,
                     double& l,double& r,double env) {
        double drive=p[5]*(.6+.4*std::sin(belt))*(.36*std::sin(rotor)+.19*std::sin(3*rotor)+.33*wind);
        double falling=p[1]*grain*(.29*n+.22*std::sin(12*rotor));
        double x=drive+gust*p[2]*wind*.43;
        double a=x+falling*(1-scatter),b=x+falling*(1+scatter);
        for(int i=0;i<3;i++) birds[i].sing(t,fs,wind,m,launch+.18*i,a,b,p[6]*automatic,p[7]*automatic);
        l+=a*env; r+=b*env;
    }
    void space(double& l,double& r,double fs,const auto& p) {
        walls.run(l,r,fs,p[8]*1.3,.44-.31*p[3],.91-.63*p[3]);
    }
};
