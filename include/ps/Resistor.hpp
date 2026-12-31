#pragma once
#include <complex>
#include "PassiveElement.hpp"
#include <memory>

namespace ps {
    class Resistor : public PassiveElement{
    public:
        Resistor() : PassiveElement() {}

        Resistor(double value) : PassiveElement(value) {}

        std::complex<double> impedance(double frequency) const override{ 
            return std::complex<double>(m_value, 0.0);
        }

        double magnitude(double frequency) const override{
            return m_value;
        }

        bool equals(const Element& other) const override{
            const auto* other_element = dynamic_cast<const Resistor*>(&other);
            if (other_element == nullptr){
                return false;
            }
            return isEqualValue(*other_element);
        }

        std::unique_ptr<Element> clone() const override {
            return std::make_unique<Resistor>(*this);
        }
        
    };
}