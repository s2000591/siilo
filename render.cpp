#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#include "Engine.h"
#include <cstdio>
#include <cstdlib>
int main(int argc,char** argv) {
#ifdef _WIN32
    _setmode(_fileno(stdout),_O_BINARY);
#endif
    Engine e;
    e.prepare(48000);
    for(int j=1;j<argc && j<=Scene::count;j++)
        e.p[j-1]=e.target[j-1]=std::clamp(std::atof(argv[j]),0.,1.);
    for(int i=0;i<48000*45;i++) {
        if(i==0) for(int key:{38,57,64,65}) e.on(key,.76);
        if(i==48000*33) e.off();
        auto s=e.tick();
        for(float& x:s) {
            if(!std::isfinite(x)) return 1;
            x*=std::min(1.,(48000*45-i)/96000.);
        }
        if(fwrite(s.data(),sizeof(float),2,stdout)!=2) return 2;
    }
}
