#include <JuceHeader.h>
#include "Engine.h"

class Instrument final : public juce::AudioProcessor {
    Engine engine;
    juce::AudioParameterChoice* mode=nullptr;
    juce::AudioParameterInt* split=nullptr;
    std::array<juce::AudioParameterFloat*,Scene::count> controls{};
public:
    Instrument():AudioProcessor(BusesProperties().withOutput("Out",juce::AudioChannelSet::stereo(),true)) {
        for(int i=0;i<Scene::count;i++) {
            controls[i]=new juce::AudioParameterFloat(juce::ParameterID{Scene::names[i],1},
                Scene::names[i],0.f,1.f,float(Scene::defaults[i]));
            addParameter(controls[i]);
        }
        addParameter(mode=new juce::AudioParameterChoice(juce::ParameterID{"Keyboard",1},
            "Keyboard",juce::StringArray{"Original","Split","Split + flock"},0));
        addParameter(split=new juce::AudioParameterInt(juce::ParameterID{"SplitNote",1},
            "First pigeon MIDI note",1,127,60));
    }
    const juce::String getName() const override { return JucePlugin_Name; }
    void prepareToPlay(double fs,int) override { engine.prepare(fs); }
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& b) const override {
        return b.getMainOutputChannelSet()==juce::AudioChannelSet::stereo();
    }
    void processBlock(juce::AudioBuffer<float>& out,juce::MidiBuffer& midi) override {
        juce::ScopedNoDenormals guard;
        for(int i=0;i<Scene::count;i++) engine.target[i]=controls[i]->get();
        engine.mode=mode->getIndex();
        engine.split=split->get();
        int pos=0;
        auto fill=[&](int end) {
            for(;pos<end;pos++) {
                auto s=engine.tick();
                out.setSample(0,pos,s[0]); out.setSample(1,pos,s[1]);
            }
        };
        for(auto event:midi) {
            fill(std::min(event.samplePosition,out.getNumSamples()));
            auto m=event.getMessage();
            if(m.isNoteOn()) engine.on(m.getNoteNumber(),m.getFloatVelocity());
            else if(m.isNoteOff()) engine.off(m.getNoteNumber());
            else if(m.isAllNotesOff() || m.isAllSoundOff()) engine.off();
            else if(m.isController() && m.getControllerNumber()==1)
                engine.pigeons.wheel=m.getControllerValue()/127.;
            else if(m.isPitchWheel()) engine.bend=(m.getPitchWheelValue()-8192)/4096.;
        }
        fill(out.getNumSamples());
        midi.clear();
    }
    bool acceptsMidi() const override {return true;}
    bool producesMidi() const override {return false;}
    bool isMidiEffect() const override {return false;}
    double getTailLengthSeconds() const override {return 26;}
    bool hasEditor() const override {return true;}
    juce::AudioProcessorEditor* createEditor() override {return new juce::GenericAudioProcessorEditor(*this);}
    int getNumPrograms() override {return 1;}
    int getCurrentProgram() override {return 0;}
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override {return {};}
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock& block) override {
        juce::MemoryOutputStream stream(block,false);
        for(auto* c:controls) stream.writeFloat(c->get());
        stream.writeInt(mode->getIndex());
        stream.writeInt(split->get());
    }
    void setStateInformation(const void* data,int bytes) override {
        constexpr int oldSize=4*Scene::count;
        if(bytes!=oldSize && bytes!=oldSize+8) return;
        juce::MemoryInputStream stream(data,size_t(bytes),false);
        for(auto* c:controls) c->setValueNotifyingHost(stream.readFloat());
        *mode=bytes==oldSize?0:juce::jlimit(0,2,stream.readInt());
        *split=bytes==oldSize?60:juce::jlimit(1,127,stream.readInt());
    }
};
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new Instrument;}
