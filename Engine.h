#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include "Scene.h"

struct Engine {
    struct Voice {
        int key = -1;
        double phase=0, companion=0, freq=0, amp=0, goal=0, pan=0, drift=0;
    };
    Scene scene;
    PigeonKeys pigeons;
    int mode=0,split=60; // 0 original, 1 split, 2 split with background flock
    uint32_t birdSeed=781;
    std::array<Voice,16> voices{};
    std::array<double,Scene::count> target=Scene::defaults, p=target;
    double fs=48000, time=0, bend=0, presence=0, bass=55, smooth=0;
    uint32_t seed=817;
    double noise() {
        seed ^= seed<<13; seed ^= seed>>17; seed ^= seed<<5;
        return double(seed)/2147483648.0-1;
    }
    void prepare(double rate) {
        *this=Engine{};
        fs=rate;
        smooth=1/(.045*fs);
    }
    void on(int key,double velocity) {
        off(key); // Also release a previous assignment after moving the split.
        if(mode && key>=split) {
            pigeons.on(key,velocity);
            return;
        }
        auto* v=&voices[0];
        for(auto& x:voices) {
            if(x.key==key){ v=&x; break; }
            if(x.amp+x.goal<v->amp+v->goal) v=&x;
        }
        v->key=key;
        v->freq=440*std::exp2((key-69)/12.);
        v->goal=.28+.72*velocity;
        v->pan=.56*noise();
        v->drift=noise();
    }
    void off(int key=-1) {
        pigeons.off(key);
        for(auto& v:voices) if(key<0 || key==v.key) v.goal=0;
    }
    std::array<float,2> tick() {
        time+=1/fs;
        for(int i=0;i<Scene::count;i++) p[i]+=smooth*(target[i]-p[i]);
        double l=0,r=0,energy=0,root=1e6;
        double rate=tau*std::exp2(bend/12)/fs;
        scene.step(time,fs,p,noise());
        for(auto& v:voices) {
            v.amp+=(v.goal-v.amp)/(fs*(v.goal>0 ? .09+.72*p[4] : .26+1.62*p[4]));
            if(v.amp<1e-6 && !v.goal) continue;
            if(v.goal) root=std::min(root,v.freq);
            energy+=v.amp;
            double d=rate*v.freq;
            v.phase+=d;
            v.companion+=d*(1+.0028*v.drift+.0016*std::sin(time*.61+4*v.pan));
            if(v.phase>=tau) v.phase-=tau;
            if(v.companion>=tau) v.companion-=tau;
            scene.voice(v,p,time,noise(),l,r);
        }
        if(root<1e6) {
            while(root>78) root*=.5;
            while(root<32) root*=2;
            bass+=(root-bass)*2/fs;
        }
        presence+=(std::min(1.,energy)-presence)*12/fs;
        scene.automatic+=smooth*((mode==1?0.:1.)-scene.automatic);
        scene.environment(p,fs,time,bass,noise(),noise(),l,r,presence);
        // Separate noise stream so that playing the bird never reseeds the grain layer.
        birdSeed=1664525u*birdSeed+1013904223u;
        pigeons.render(fs,bend,p[6],double(birdSeed)/2147483648.-1,l,r);
        scene.space(l,r,fs,p);
        return {float(.88*std::tanh(.25*l)),float(.88*std::tanh(.25*r))};
    }
};
