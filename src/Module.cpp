#include "Module.h"

int Module::nextId_ = 1;

Module::Module(int id, std::string name, std::string category, Durability durability,
    EnergyConsumption consumption, Capacity capacity, double efficiency)
    : id_(id), name_(std::move(name)), category_(std::move(category)),
    durability_(std::move(durability)), consumption_(std::move(consumption)),
    capacity_(std::move(capacity)), efficiency_(efficiency),
    state_(ModuleState::Operational), active_(false), position_(-1), storedEnergy_(0.0) {
}

int Module::generateId() { return nextId_++; }
int Module::getId() const { return id_; }
const std::string& Module::getName() const { return name_; }
const std::string& Module::getCategory() const { return category_; }
Durability& Module::getDurability() { return durability_; }
EnergyConsumption& Module::getConsumption() { return consumption_; }
Capacity& Module::getCapacity() { return capacity_; }
double Module::getEfficiency() const { return efficiency_; }
ModuleState Module::getState() const { return state_; }
bool Module::isActive() const { return active_; }
void Module::setPosition(int pos) { position_ = pos; }
int Module::getPosition() const { return position_; }
double Module::getStoredEnergy() const { return storedEnergy_; }

void Module::activate() {
    if (state_ == ModuleState::Operational and durability_.getCurrent() > 0) {
        active_ = true;
        notify({ EventType::Activated, id_, 0 });
    }
}

void Module::deactivate() {
    if (active_) {
        active_ = false;
        notify({ EventType::Deactivated, id_, 0 });
    }
}

void Module::setState(ModuleState state) {
    state_ = state;
    if (state_ == ModuleState::Emergency or state_ == ModuleState::Destroyed) {
        active_ = false;
    }
}

void Module::damage(int amount) {
    if (state_ == ModuleState::Destroyed) return;
    durability_.damage(amount);
    notify({ EventType::Damaged, id_, amount });
    if (durability_.getCurrent() == 0) {
        setState(ModuleState::Destroyed);
        notify({ EventType::Destroyed, id_, 0 });
    }
}

void Module::repair(int amount) {
    if (state_ == ModuleState::Destroyed) return;
    durability_.repair(amount);
    if (state_ == ModuleState::Emergency and durability_.getCurrent() > 0) {
        setState(ModuleState::Repair);
    }
}

void Module::generateEnergy(double amount) {
    if (category_ == "Energy" and active_) {
        storedEnergy_ += amount;
    }
}

Module& Module::operator-(int damageAmount) {
    damage(damageAmount);
    return *this;
}

Module& Module::operator+(int repairAmount) {
    repair(repairAmount);
    return *this;
}

Module& Module::operator>>(Module& target) {
    double transfer = std::min(storedEnergy_, 15.0);
    if (transfer > 0.0) {
        storedEnergy_ -= transfer;
        target.repair(static_cast<int>(transfer));
        notify({ EventType::EnergyConsumed, id_, 0 });
    }
    return target;
}

void Module::subscribe(IObserver* observer) { observers_.push_back(observer); }
void Module::unsubscribe(IObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
}
void Module::notify(const ModuleEvent& event) {
    for (auto* obs : observers_) {
        obs->onModuleEvent(event);
    }
}

class ResidentialModule : public Module {
protected:
    ResidentialModule(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : Module(id, std::move(name), "Residential", std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
};

class CrewCabin : public ResidentialModule {
public:
    CrewCabin(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResidentialModule(id, std::move(name), std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
    std::unique_ptr<Module> clone() const override { return std::make_unique<CrewCabin>(*this); }
    std::string getType() const override { return "CrewCabin"; }
};

class MedicalCabin : public ResidentialModule {
public:
    MedicalCabin(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResidentialModule(id, std::move(name), std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
    std::unique_ptr<Module> clone() const override { return std::make_unique<MedicalCabin>(*this); }
    std::string getType() const override { return "MedicalCabin"; }
};

class EnergyModule : public Module {
protected:
    EnergyModule(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : Module(id, std::move(name), "Energy", std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
};

class SolarModule : public EnergyModule {
public:
    SolarModule(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : EnergyModule(id, std::move(name), std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
    std::unique_ptr<Module> clone() const override { return std::make_unique<SolarModule>(*this); }
    std::string getType() const override { return "SolarModule"; }
};

class ReactorModule : public EnergyModule {
public:
    ReactorModule(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : EnergyModule(id, std::move(name), std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
    std::unique_ptr<Module> clone() const override { return std::make_unique<ReactorModule>(*this); }
    std::string getType() const override { return "ReactorModule"; }
};

class ResearchModule : public Module {
protected:
    ResearchModule(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : Module(id, std::move(name), "Research", std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
};

class BiologyLab : public ResearchModule {
public:
    BiologyLab(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResearchModule(id, std::move(name), std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
    std::unique_ptr<Module> clone() const override { return std::make_unique<BiologyLab>(*this); }
    std::string getType() const override { return "BiologyLab"; }
};

class PhysicsLab : public ResearchModule {
public:
    PhysicsLab(int id, std::string name, Durability durability, EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResearchModule(id, std::move(name), std::move(durability), std::move(consumption), std::move(capacity), efficiency) {
    }
    std::unique_ptr<Module> clone() const override { return std::make_unique<PhysicsLab>(*this); }
    std::string getType() const override { return "PhysicsLab"; }
};

std::unique_ptr<Module> StandardModuleFactory::createCrewCabin() const {
    return std::make_unique<CrewCabin>(Module::generateId(), "Std Crew", Durability(100), EnergyConsumption(4.5), Capacity(10), 80.0);
}
std::unique_ptr<Module> StandardModuleFactory::createMedicalCabin() const {
    return std::make_unique<MedicalCabin>(Module::generateId(), "Std Med", Durability(90), EnergyConsumption(6.0), Capacity(6), 85.0);
}
std::unique_ptr<Module> StandardModuleFactory::createSolarModule() const {
    return std::make_unique<SolarModule>(Module::generateId(), "Std Solar", Durability(80), EnergyConsumption(1.0), Capacity(0), 70.0);
}
std::unique_ptr<Module> StandardModuleFactory::createReactorModule() const {
    return std::make_unique<ReactorModule>(Module::generateId(), "Std Reactor", Durability(120), EnergyConsumption(12.0), Capacity(0), 75.0);
}
std::unique_ptr<Module> StandardModuleFactory::createBiologyLab() const {
    return std::make_unique<BiologyLab>(Module::generateId(), "Std Bio", Durability(95), EnergyConsumption(8.0), Capacity(4), 90.0);
}
std::unique_ptr<Module> StandardModuleFactory::createPhysicsLab() const {
    return std::make_unique<PhysicsLab>(Module::generateId(), "Std Phys", Durability(100), EnergyConsumption(9.0), Capacity(3), 88.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createCrewCabin() const {
    return std::make_unique<CrewCabin>(Module::generateId(), "Adv Crew", Durability(150), EnergyConsumption(3.5), Capacity(14), 95.0);
}
std::unique_ptr<Module> AdvancedModuleFactory::createMedicalCabin() const {
    return std::make_unique<MedicalCabin>(Module::generateId(), "Adv Med", Durability(140), EnergyConsumption(5.0), Capacity(9), 97.0);
}
std::unique_ptr<Module> AdvancedModuleFactory::createSolarModule() const {
    return std::make_unique<SolarModule>(Module::generateId(), "Adv Solar", Durability(130), EnergyConsumption(0.7), Capacity(0), 92.0);
}
std::unique_ptr<Module> AdvancedModuleFactory::createReactorModule() const {
    return std::make_unique<ReactorModule>(Module::generateId(), "Adv Reactor", Durability(180), EnergyConsumption(10.0), Capacity(0), 94.0);
}
std::unique_ptr<Module> AdvancedModuleFactory::createBiologyLab() const {
    return std::make_unique<BiologyLab>(Module::generateId(), "Adv Bio", Durability(145), EnergyConsumption(6.5), Capacity(6), 98.0);
}
std::unique_ptr<Module> AdvancedModuleFactory::createPhysicsLab() const {
    return std::make_unique<PhysicsLab>(Module::generateId(), "Adv Phys", Durability(150), EnergyConsumption(7.5), Capacity(5), 96.0);
}