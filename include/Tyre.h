#pragma once

#include <string>

class Tyre {
public:
    enum class Compound { Soft, Medium, Hard, Intermediate, Wet };

    virtual ~Tyre() = default;

    virtual Compound compound() const noexcept = 0;
    virtual double wear() const noexcept = 0;          // 0.0 (new) .. 1.0 (worn)
    virtual double temperature() const noexcept = 0;   // Celsius

    virtual void onLap(double trackStressFactor, double aggressionFactor) = 0;
    virtual double gripModifier() const noexcept = 0;

    static std::string compoundToString(Compound c);
};

class SimpleTyre final : public Tyre {
public:
    SimpleTyre(Compound compound, double degradationPerLap);

    Compound compound() const noexcept override;
    double wear() const noexcept override;
    double temperature() const noexcept override;

    void onLap(double trackStressFactor, double aggressionFactor) override;
    double gripModifier() const noexcept override;
    double degradationPerLap() const noexcept;

private:
    Compound compound_;
    double degradationPerLap_{};
    double wear_{};
    double temperature_{};
};
