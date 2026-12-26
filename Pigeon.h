#pragma once
#include "Space.h"

// The same throat model drives the autonomous flock and the keyboard birds.
inline double pigeonTone(double phase,double trill,double breath) {
    return trill*(std::sin(phase+.21*std::sin(phase*2))+.28*std::sin(2*phase)+.035*breath);
}
struct PigeonKeys {
    struct Bird {
        int key=-1;
        double phase=0,age=0,level=0,velocity=0,hz=0,pan=0;
        bool held=false;
    };
    std::array<Bird,6> flock{};
    double wheel=0,expression=0;
    void on(int key,double velocity) {
        Bird* b=&flock[0];
        for(auto& x:flock) {
            if(x.key==key){b=&x;break;}
            if(x.level+2*x.held<b->level+2*b->held) b=&x;
        }
        b->held=true;
        b->key=key;
        b->age=0;
        b->velocity=velocity;
        b->hz=440*std::exp2((key-69)/12.);
        b->pan=.43*std::sin(key*1.78);
    }
    void off(int key) {
        for(auto& b:flock) if(key<0 || b.key==key) b.held=false;
    }
    void render(double fs,double bend,double gain,double noise,double& l,double& r) {
        expression+=(wheel-expression)*30/fs;
        for(auto& b:flock) {
            if(!b.held && b.level<1e-6) continue;
            b.age+=1/fs;
            // Each held note breathes through a long syllable and a short answer.
            double q=std::fmod(b.age,1.34);
            double u=q<.88?q/.88:(q-.88)/.46;
            double arch=std::sin(.5*tau*u);
            double strength=(q<.88?1.:.64)*(.25+.75*b.velocity);
            double goal=b.held?strength*(.12+.88*arch*arch):0;
            b.level+=(goal-b.level)/(fs*(b.held?.016:.068));
            double scoop=-.88*std::exp(-b.age*19);
            double vibrato=(.045+.23*expression)*std::sin(35*b.age);
            double semis=bend+scoop+vibrato+.32*(.5-u);
            double hz=b.hz*std::exp2(semis/12.);
            b.phase=std::fmod(b.phase+tau*hz/fs,tau);
            double trill=1-(.15+.22*expression)*(1-std::sin(tau*24*b.age));
            double x=.63*gain*b.level*pigeonTone(b.phase,trill,noise);
            l+=x*(1-b.pan); r+=x*(1+b.pan);
        }
    }
};
