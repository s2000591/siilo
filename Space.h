#pragma once
#include <array>
#include <cmath>
#include <algorithm>
constexpr double tau=6.283185307179586;
// Cross-coupled wall reflections. Fixed storage, no allocation during playback.
struct Space {
    std::array<float,16384> left{},right{};
    unsigned head=0;
    double a=0,b=0;
    void run(double& l,double& r,double fs,double mix,double damping,double feedback) {
        auto ix=[&](double sec){return (head-unsigned(sec*fs))&16383u;};
        a+=damping*(left[ix(.0517)]-a);
        b+=damping*(right[ix(.0691)]-b);
        left[head]=float(.5*l+feedback*.7071*(a+b));
        right[head]=float(.5*r+feedback*.7071*(a-b));
        head=(head+1)&16383;
        l+=mix*a; r+=mix*b;
    }
};
