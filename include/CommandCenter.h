#pragma once
#include "Module.h"
#include "Station.h"
#include "Environment.h"
#include <memory>
#include <iostream>

class CommandCenter : public IObserver {
private:
    std::unique_ptr<Station> station_;
    std::unique_ptr<EnvironmentProxy> environment_;
    int resources_;
public:
    CommandCenter(int maxModules);

    Station& getStation();
    void setEnvironment(std::unique_ptr<Environment> env);
    CommandCenter& operator+=(int amount);
    int getResources() const;
    void transferEnergy(int fromId, int toId);
    void addModule(std::unique_ptr<Module> mod);
    void onModuleEvent(const ModuleEvent& event) override;
    void tick(int tickNum);
    void processRemovals();
};