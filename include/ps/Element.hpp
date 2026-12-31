#pragma once
#include <complex>
#include <memory>

namespace ps {
    class Element{
    public: 
        virtual ~Element() {};

        virtual std::complex<double> impedance(double frequency) const = 0;
        virtual double magnitude(double frequency) const = 0;
        
        virtual bool equals(const Element& other) const = 0;

        virtual std::unique_ptr<Element> clone() const = 0;

        bool operator==(const Element& other) const {
            return (*this).equals(other);
        }

        bool operator!=(const Element& other) const {
            return !((*this).equals(other));
        }
    };
}