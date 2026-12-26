#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#include "Engine.h"
#include <cstdio>
#include <cstdlib>
#include <string_view>
int main(int argc,char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdout),_O_BINARY);
#endif
    Engine e;
    e.prepare(48000);
    std::string_view preset=argc>1 ? argv[1] : "";
    bool solo=preset=="solo", flock=preset=="flock";
    bool split=solo || flock || preset=="split";
    if(split) {
        e.mode=flock?2:1;
        e.target[6]=e.p[6]=.98;
        e.target[0]=e.p[0]=.42;
    }
    if(!split) for(int j=1;j<argc && j<=Scene::count;j++)
        e.p[j-1]=e.target[j-1]=std::clamp(std::atof(argv[j]),0.,1.);
    for(int i=0;i<48000*45;i++) {
        if(!split && i==0) for(int key:{38,57,64,65}) e.on(key,.76);
        if(split && i<48000*33) {
            if(!solo && i==0) for(int key:{38,45,53,57}) e.on(key,.66);
            // Identical upper keyboard in all three comparisons.
            constexpr int notes[]={62,65,69,67,64,62,69,65,72,69};
            int slot=i/(3*48000);
            int pos=i%(3*48000);
            int key=notes[slot%10];
            if(pos==0) e.on(key,.55+.13*(slot%4));
            if(pos==48000*2) e.off(key);
            if(slot>=6 && pos==24000) e.on(key+7,.56);
            if(slot>=6 && pos==108000) e.off(key+7);
            e.pigeons.wheel=.5-.5*std::cos(tau*i/(48000.*12));
        }
        if(i==48000*33) e.off();
        auto s=e.tick();
        for(float& x:s) {
            if(!std::isfinite(x)) return 1;
            x*=std::min(1.,(48000*45-i)/96000.);
        }
        if(fwrite(s.data(),sizeof(float),2,stdout)!=2) return 2;
    }
}
