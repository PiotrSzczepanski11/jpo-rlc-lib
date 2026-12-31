#pragma once
#include "PassiveElement.hpp"
#include <stdexcept>
#include <complex>
#include <numbers>
#include <cmath>
#include <memory>

namespace ps {
    class Inductor : public PassiveElement{
    public:
        Inductor() : PassiveElement() {} 

        Inductor(double value) : PassiveElement(value) {}

        std::complex<double> impedance(double frequency) const override{
            if (frequency <= 0){
                throw std::invalid_argument("Frequency must be positive.");
            }
            const double omega = (2.0) * std::numbers::pi_v<double> * frequency;
            const double reactance  = (omega * m_value);
            return std::complex<double>((0.0), reactance);
        }

        double magnitude(double frequency) const override{ 
            return std::abs(impedance(frequency));
        }
        
        bool equals(const Element& other) const override{
            const auto* other_element = dynamic_cast<const Inductor*>(&other);
            if (other_element == nullptr){
                return false;
            }
            return isEqualValue(*other_element);
        }

        std::unique_ptr<Element> clone() const override {
            return std::make_unique<Inductor>(*this);
        }
    };
}