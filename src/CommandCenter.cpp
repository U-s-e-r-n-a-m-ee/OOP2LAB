#include "CommandCenter.h"
#include <ciso646>

CommandCenter::CommandCenter(int maxModules)
    : station_(std::make_unique<Station>(maxModules)), resources_(0) {
}

Station& CommandCenter::getStation() { return *station_; }

void CommandCenter::setEnvironment(std::unique_ptr<Environment> env) {
    environment_ = std::make_unique<EnvironmentProxy>(std::move(env));
}

CommandCenter& CommandCenter::operator+=(int amount) {
    if (amount > 0) resources_ += amount;
    return *this;
}

int CommandCenter::getResources() const { return resources_; }

void CommandCenter::transferEnergy(int fromId, int toId) {
    try {
        Module& from = station_->findById(fromId);
        Module& to = station_->findById(toId);
        if (from.getCategory() == "Energy" and from.isActive()) {
            from >> to;
            std::cout << "Energy transferred from " << fromId << " to " << toId << "\n";
        }
        else {
            std::cout << "Source module cannot transfer energy.\n";
        }
    }
    catch (const std::exception& e) {
        std::cout << "Transfer error: " << e.what() << "\n";
    }
}

void CommandCenter::addModule(std::unique_ptr<Module> mod) {
    mod->subscribe(this);
    station_->addModule(std::move(mod));
}

void CommandCenter::onModuleEvent(const ModuleEvent& event) {
    if (event.type == EventType::Destroyed) {
        std::cout << "Center: Module " << event.moduleId << " destroyed! Removal scheduled.\n";
        station_->markForRemoval(event.moduleId);
    }
    else if (event.type == EventType::Damaged) {
        std::cout << "Center: Module " << event.moduleId << " took " << event.damage << " damage.\n";
    }
    else if (event.type == EventType::Activated) {
        std::cout << "Center: Module " << event.moduleId << " activated.\n";
    }
}

void CommandCenter::tick(int tickNum) {
    if (environment_) {
        for (auto& mod : *station_) {
            environment_->applyEffect(mod, tickNum);
            mod.generateEnergy(5.0);
        }
        station_->processPendingRemovals();
    }
}

void CommandCenter::processRemovals() {
    station_->processPendingRemovals();
}