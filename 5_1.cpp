#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
#include <locale>

struct TrajectoryPoint {
    double x, y;
    double V;
    double fuel;
    TrajectoryPoint(double xx = 0, double yy = 0, double vv = 0, double ff = 0)
        : x(xx), y(yy), V(vv), fuel(ff) {
    }
};

class Aircraft {
public:
    double mass;
    double P;
    double Cp;
    double Cx, Cy;

    Aircraft(double m, double thrust, double cp, double cx, double cy)
        : mass(m), P(thrust), Cp(cp), Cx(cx), Cy(cy) {
    }

    double accelerationX(double V) {
        double drag = 0.5 * Cx * V * V;
        return (P - drag) / mass;
    }

    double accelerationY(double V) {
        double lift = 0.5 * Cy * V * V;
        return (lift - mass * 9.8) / mass;
    }

    double fuelConsumed(double dt) {
        return Cp * P * dt;
    }
};

int main() {
    setlocale(LC_ALL, "rus");

    Aircraft ac(1000, 5000, 0.01, 0.5, 0.3);

    double dt = 1.0;
    double totalTime = 10.0;
    double x = 0, y = 0, V = 0, fuel = 0;

    std::vector<TrajectoryPoint> trajectory;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "t\tX\tY\tV\tFuel\n";

    for (double t = 0; t <= totalTime; t += dt) {
        double ax = ac.accelerationX(V);
        double ay = ac.accelerationY(V);

        V += sqrt(ax * ax + ay * ay) * dt;
        x += V * dt;
        y += V * dt;
        fuel += ac.fuelConsumed(dt);

        trajectory.push_back(TrajectoryPoint(x, y, V, fuel));

        std::cout << t << "\t" << x << "\t" << y << "\t" << V << "\t" << fuel << "\n";
    }

    return 0;