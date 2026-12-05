#pragma once
#include <string>
#include <memory>
#include <vector>
#include <stdexcept>
#include <algorithm>

enum class EventType {
    Activated,
    Deactivated,
    Damaged,
    Destroyed,
    EnergyConsumed
};

struct ModuleEvent {
    EventType type;
    int moduleId;
    int damage;
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onModuleEvent(const ModuleEvent& event) = 0;
};

class IObservable {
public:
    virtual ~IObservable() = default;
    virtual void subscribe(IObserver* observer) = 0;
    virtual void unsubscribe(IObserver* observer) = 0;
    virtual void notify(const ModuleEvent& event) = 0;
};

class Durability {
public:
    Durability(int maxValue) : current_(maxValue), max_(maxValue) {
        if (max_ <= 0) throw std::invalid_argument("Max durability must be positive");
    }
    int getCurrent() const { return current_; }
    int getMax() const { return max_; }
    void damage(int amount) {
        if (amount < 0) throw std::invalid_argument("Damage must be non-negative");
        current_ = std::max(0, current_ - amount);
    }
    void repair(int amount) {
        if (amount < 0) throw std::invalid_argument("Repair must be non-negative");
        current_ = std::min(max_, current_ + amount);
    }
private:
    int current_;
    int max_;
};

class EnergyConsumption {
public:
    EnergyConsumption(double value = 0.0) : value_(value) {
        if (value_ < 0.0) throw std::invalid_argument("Energy consumption must be non-negative");
    }
    double getValue() const { return value_; }
    void setValue(double value) {
        if (value < 0.0) throw std::invalid_argument("Energy consumption must be non-negative");
        value_ = value;
    }
private:
    double value_;
};

class Capacity {
public:
    Capacity(int value = 0) : value_(value) {
        if (value_ < 0) throw std::invalid_argument("Capacity must be non-negative");
    }
    int getValue() const { return value_; }
private:
    int value_;
};

enum class ModuleState { Operational, Repair, Emergency, Destroyed };

class Module : public IObservable {
public:
    Module(int id, std::string name, std::string category, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency);
    virtual ~Module() = default;

    int getId() const;
    const std::string& getName() const;
    const std::string& getCategory() const;
    Durability& getDurability();
    EnergyConsumption& getConsumption();
    Capacity& getCapacity();
    double getEfficiency() const;
    ModuleState getState() const;
    bool isActive() const;
    void setPosition(int pos);
    int getPosition() const;

    void activate();
    void deactivate();
    void setState(ModuleState state);
    void damage(int amount);
    void repair(int amount);

    Module& operator-(int damageAmount);
    Module& operator+(int repairAmount);
    Module& operator>>(Module& target);

    void subscribe(IObserver* observer) override;
    void unsubscribe(IObserver* observer) override;
    void notify(const ModuleEvent& event) override;

    virtual std::unique_ptr<Module> clone() const = 0;
    virtual std::string getType() const = 0;
    static int generateId();

protected:
    int id_;
    std::string name_;
    std::string category_;
    Durability durability_;
    EnergyConsumption consumption_;
    Capacity capacity_;
    double efficiency_;
    ModuleState state_;
    bool active_;
    int position_;
    static int nextId_;
    std::vector<IObserver*> observers_;
};

class ModuleFactory {
public:
    virtual ~ModuleFactory() = default;
    virtual std::unique_ptr<Module> createCrewCabin() const = 0;
    virtual std::unique_ptr<Module> createMedicalCabin() const = 0;
    virtual std::unique_ptr<Module> createSolarModule() const = 0;
    virtual std::unique_ptr<Module> createReactorModule() const = 0;
    virtual std::unique_ptr<Module> createBiologyLab() const = 0;
    virtual std::unique_ptr<Module> createPhysicsLab() const = 0;
};

class StandardModuleFactory : public ModuleFactory {
public:
    std::unique_ptr<Module> createCrewCabin() const override;
    std::unique_ptr<Module> createMedicalCabin() const override;
    std::unique_ptr<Module> createSolarModule() const override;
    std::unique_ptr<Module> createReactorModule() const override;
    std::unique_ptr<Module> createBiologyLab() const override;
    std::unique_ptr<Module> createPhysicsLab() const override;
};

class AdvancedModuleFactory : public ModuleFactory {
public:
    std::unique_ptr<Module> createCrewCabin() const override;
    std::unique_ptr<Module> createMedicalCabin() const override;
    std::unique_ptr<Module> createSolarModule() const override;
    std::unique_ptr<Module> createReactorModule() const override;
    std::unique_ptr<Module> createBiologyLab() const override;
    std::unique_ptr<Module> createPhysicsLab() const override;
};