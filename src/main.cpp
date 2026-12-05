#include "CommandCenter.h"
#include "ExternalObject.h"
#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    CommandCenter center(10);
    StandardModuleFactory stdFactory;

    center.addModule(stdFactory.createCrewCabin());
    center.addModule(stdFactory.createSolarModule());
    center.addModule(stdFactory.createBiologyLab());

    std::cout << "Станция собрана. Окружение EarthOrbit.\n";
    center.setEnvironment(std::make_unique<EarthOrbit>());
    center.tick(1);

    for (auto& mod : center.getStation()) {
        mod.activate();
    }

    std::cout << "\nОкружение сменено на DeepSpace.\n";
    center.setEnvironment(std::make_unique<DeepSpace>());
    center.tick(2);
    center.tick(3);

    std::cout << "\nВзаимодействие с SolarStorm.\n";
    SolarStorm storm(20);
    storm.interact(center, center.getStation());

    std::cout << "\nВзаимодействие с CargoContainer.\n";
    CargoContainer cargo(50);
    cargo.interact(center, center.getStation());
    std::cout << "Ресурсов в центре: " << center.getResources() << "\n";

    std::cout << "\nПередача энергии от Solar к Bio.\n";
    center.transferEnergy(2, 3);

    std::cout << "\nВзаимодействие с MeteorShower.\n";
    MeteorShower meteor(100);
    meteor.interact(center, center.getStation());

    std::cout << "Размер станции после удаления разрушенных модулей: " << center.getStation().size() << "\n";

    std::cout << "\nОкружение сменено на AsteroidField.\n";
    center.setEnvironment(std::make_unique<AsteroidField>());
    center.tick(4);

    return 0;
}