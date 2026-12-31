#include <iostream>
#include <vector>
#include "PassiveElement.hpp"
#include "Resistor.hpp"
#include "Capacitor.hpp"
#include "Inductor.hpp"
#include "Element.hpp"
#include "Branch.hpp"

int main() {
    const double freq = 1000.0;

    std::vector<ps::Element*> elements;
    elements.push_back(new ps::Resistor(1e2));
    elements.push_back(new ps::Capacitor(1e-6));
    elements.push_back(new ps::Inductor(1e-2));

    for (const ps::Element* el : elements) {
        std::cout << "Impedance Z = " << el->impedance(freq);
        std::cout << ", Magnitude |Z| = " << el->magnitude(freq)<<std::endl;
    }

    ps::Capacitor c1(1e2);

    ps::Resistor r1(100);
    ps::Resistor r2(100);
    ps::Resistor r3(200);

    ps::Branch r12 = (r1 + r2);
    std::cout << "R12 Z = " << r12.impedance(freq) <<std::endl;
    ps::Branch r123 = r12 | r3;
    std::cout << "R123 Z = " << r123.impedance(freq) <<std::endl;
    
    //ps::Branch r4 = (r1 + r2) | r3;
    //std::cout << "R4 Z = " << r4.impedance(freq) <<std::endl;
    //std::cout << "R4 empty = " << r4.is_empty() <<std::endl;
    //std::cout << "R4 size = " << r4.size() <<std::endl;

    for (ps::Element* el : elements) {
        delete el;
    }

    return 0;
}