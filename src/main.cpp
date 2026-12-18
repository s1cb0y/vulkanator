#include "vknator_engine.h"
#include "demo_app.h"
#include <iostream>
#include "vknator_log.h"

int main (int argc, char* argv[]){
    vknator::Log::Init();
    VknatorEngine engine = VknatorEngine();
    if (engine.Init()){
        DemoApp app;
        engine.Run(app);
        engine.Deinit();
    }
    return 0;
}