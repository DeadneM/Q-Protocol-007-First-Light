#include "../src/runtime/ControllerBindings.h"
#include <cstdio>
#include <cstdlib>
using namespace qp::experimental;
static void Check(bool value){if(!value)std::abort();}
int main(){
    ControllerCapture capture;Binding value{8,0,false};
    Check(!capture.Step(1,value)); // Ignore held button at capture start.
    Check(!capture.Step(0,value));
    Check(!capture.Step(2,value));
    Check(capture.Step(0,value) && value.button==2 && !value.chord);
    capture={};Check(!capture.Step(0,value));
    Check(!capture.Step(0x100,value));
    Check(capture.Step(0x1100,value) && value.button==0x1000 && value.modifier==0x100 && value.chord);
    capture={};Check(!capture.Step(0,value));
    Check(!capture.Step(3,value)); // Ambiguous simultaneous press is not guessed.
    Check(!capture.Step(0,value));
    Check(!capture.Step(0x10000,value));
    Check(capture.Step(0,value) && value.button==0x10000 && !value.chord);
    std::array<Binding,ActionCount> b{};b[Ground]={1,0,false};b[Drop]={1,2,true};b[Menu]={4,0,false};
    ControllerEdges e;
    Check(e.Step(1,true,true,true,b)==0); // Connection with held button.
    Check(e.Step(0,true,true,true,b)==0);
    Check(e.Step(1,true,true,true,b)==(1u<<Ground));
    Check(e.Step(1,true,true,true,b)==0);
    e.Step(0,true,true,true,b);
    Check(e.Step(3,true,true,true,b)==(1u<<Drop)); // Chord wins.
    Check(e.Step(3,true,true,true,b)==0);
    e.Step(0,true,true,true,b);
    Check(e.Step(1,true,true,false,b)==0);
    Check(e.Step(1,true,true,true,b)==0); // No deferred press after menu/pause.
    e.Step(0,true,true,true,b);
    Check(e.Step(4,true,true,false,b)==(1u<<Menu));
    e.Step(0,false,true,true,b);
    Check(e.Step(3,true,true,true,b)==0); // Reconnect latch.
    e.Step(0,true,true,true,b);b[Ammo]=b[Ground];
    Check(e.Step(1,true,true,true,b)==0); // Duplicate simple bindings rejected.
    e.Step(0,true,true,true,b);b[Drop].modifier=1;
    Check(!(e.Step(1,true,true,true,b)&(1u<<Drop)));
    std::puts("Controller edges PASS: simple/chord priority, held inputs, duplicate bindings and reconnect safety. Native actions not tested.");
}
