#include "CommandCenter.h"
#include "ExternalObject.h"
#include <iostream>

int main() {
    CommandCenter center(10);
    StandardModuleFactory stdFactory;

    center.addModule(stdFactory.createCrewCabin());
    center.addModule(stdFactory.createSolarModule());
    center.addModule(stdFactory.createBiologyLab());

    std::cout << "Station assembled. Environment set to EarthOrbit.\n";
    center.setEnvironment(std::make_unique<EarthOrbit>());
    center.tick(1);

    for (auto& mod : center.getStation()) {
        mod.activate();
    }

    std::cout << "\nEnvironment changed to DeepSpace.\n";
    center.setEnvironment(std::make_unique<DeepSpace>());
    center.tick(2);
    center.tick(3);

    std::cout << "\nInteraction with SolarStorm.\n";
    SolarStorm storm(20);
    storm.interact(center, center.getStation());

    std::cout << "\nInteraction with CargoContainer.\n";
    CargoContainer cargo(50);
    cargo.interact(center, center.getStation());
    std::cout << "Center resources: " << center.getResources() << "\n";

    std::cout << "\nTransferring energy from Solar to Bio.\n";
    center.transferEnergy(2, 3);

    std::cout << "\nInteraction with MeteorShower.\n";
    MeteorShower meteor(100);
    meteor.interact(center, center.getStation());

    std::cout << "Station size after removals: " << center.getStation().size() << "\n";

    std::cout << "\nEnvironment changed to AsteroidField.\n";
    center.setEnvironment(std::make_unique<AsteroidField>());
    center.tick(4);

    return 0;
}