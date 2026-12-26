#include "Engine.h"
#include <cassert>
int main() {
    for(double fs : {44100.,48000.,96000.}) {
        Engine e;
        e.prepare(fs);
        for(int i=0;i<500;i++) assert(e.tick()[0]==0);
        e.mode=1;
        e.on(60,.85);
        double peak=0;
        for(int i=0;i<fs*.4;i++) peak=std::max(peak,std::abs(double(e.tick()[0])));
        assert(peak>.05 && e.presence==0);
        e.on(59,.7);
        assert(e.voices[0].key==59);
        e.split=65;
        e.off(60);
        assert(!e.pigeons.flock[0].held && e.voices[0].goal>0);
        e.on(60,.65);
        assert(e.voices[1].key==60);
        for(int k=65;k<77;k++) e.on(k,.8);
        for(auto& bird:e.pigeons.flock) assert(bird.held);
        assert(e.voices[0].goal>0);
        e.mode=0;
        e.off();
        for(auto& bird:e.pigeons.flock) assert(!bird.held);
        e.prepare(fs);
        for(int i=0;i<32;i++) e.on(30+i,1);
        e.target.fill(1);
        for(int i=0;i<fs;i++) {
            if(i%3000==0) e.target[0]=(i/3000%9)/8.;
            for(float x:e.tick()) assert(std::isfinite(x) && std::abs(x)<.89);
        }
        e.off();
        e.target[4]=0;
        for(int i=0;i<fs*8;i++) e.tick();
        for(float x:e.tick()) assert(std::abs(x)<.0001);
    }
}
