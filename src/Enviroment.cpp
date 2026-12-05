#include "Environment.h"

void ResidentialStrategy::apply(Module& module, int power) const {
    module.getDurability().damage(power);
    module.setState(ModuleState::Emergency);
}

void EnergyStrategy::apply(Module& module, int power) const {
    module.getDurability().damage(power * 2);
    module.getConsumption().setValue(module.getConsumption().getValue() * 1.5);
}

void ResearchStrategy::apply(Module& module, int power) const {
    module.getDurability().damage(power / 2);
    module.deactivate();
}

void EarthOrbit::applyEffect(Station& station, int tick) {}

DeepSpace::DeepSpace() {
    resStrategy_ = std::make_unique<ResidentialStrategy>();
    engStrategy_ = std::make_unique<EnergyStrategy>();
    sciStrategy_ = std::make_unique<ResearchStrategy>();
}

void DeepSpace::applyEffect(Station& station, int tick) {
    if (tick % 2 == 0) return;
    for (auto& mod : station) {
        if (mod.getCategory() == "Residential") {
            resStrategy_->apply(mod, getExtraDamage());
        }
        else if (mod.getCategory() == "Energy") {
            engStrategy_->apply(mod, getExtraDamage());
        }
        else if (mod.getCategory() == "Research") {
            sciStrategy_->apply(mod, getExtraDamage());
        }
    }
}

void AsteroidField::applyEffect(Station& station, int tick) {
    for (auto& mod : station) {
        if (mod.getCategory() != "Research") {
            mod.getDurability().damage(getExtraDamage());
        }
    }
}

EnvironmentProxy::EnvironmentProxy(std::unique_ptr<Environment> env) : realEnvironment_(std::move(env)) {}

std::string EnvironmentProxy::getName() const { return realEnvironment_->getName(); }
double EnvironmentProxy::getConsumptionModifier() const { return realEnvironment_->getConsumptionModifier(); }
int EnvironmentProxy::getExtraDamage() const { return realEnvironment_->getExtraDamage(); }

bool EnvironmentProxy::canApplyEffect(const Module& module) const {
    if (realEnvironment_->getName() == "AsteroidField" and module.getCategory() == "Research") {
        return false;
    }
    return true;
}

void EnvironmentProxy::applyEffect(Station& station, int tick) {
    realEnvironment_->applyEffect(station, tick);
}