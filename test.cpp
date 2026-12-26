#include "Engine.h"
#include <cassert>
int main() {
    for(double fs : {44100.,48000.,96000.}) {
        Engine e;
        e.prepare(fs);
        for(int i=0;i<500;i++) assert(e.tick()[0]==0);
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
