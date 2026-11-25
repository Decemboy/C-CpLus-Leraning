#include <iostream>

using namespace std;

class Cstudent_HZ {

private:

    double initialQ;

    double fuelQ;

    double burnT;

    double* F;

    double burnV;

    double Vmax;

    double Hmax;

public:

    Cstudent_HZ(double iq, double fq, double bt, double bv, double f) {

        initialQ = iq;

        fuelQ = fq;

        burnT = bt;

        burnV = bv;

        F = new double(f);

        Vmax = 0.0;

        Hmax = 0.0;

    }

    Cstudent_HZ(const Cstudent_HZ& a) {

        initialQ = a.initialQ;

        fuelQ = a.fuelQ;

        burnT = a.burnT;

        burnV = a.burnV;

        F = new double(*(a.F));

        Vmax = a.Vmax;

        Hmax = a.Hmax;

    }

    ~Cstudent_HZ() {

        delete F;

    }

    void calculate_fly() {

        double FuelQ = fuelQ;

        double v = 0.0;

        double h = 0.0;

        double t = 0.0;

        double deltaT = 0.01;

        double nowF = *F;

        double g = 9.8;

        while (1) {

            if (t < burnT && FuelQ > 0) {

                FuelQ -= burnV * deltaT;

                if (FuelQ < 0) FuelQ = 0;

            } else {

                nowF = 0;

            }

            double nowQ = initialQ + FuelQ;

            double G = nowQ * g;

            double a = (nowF - G) / nowQ;

            v += a * deltaT;

            h += v * deltaT;

            if (v > Vmax) Vmax = v;

            if (h > Hmax) Hmax = h;

            if (nowF == 0 && v <= 0) {

                break;  }

            t += deltaT;  }

    }

    void output() {

        cout << "initialQ: " << initialQ << "fuelQ: " << fuelQ 

             << "F: " << *F << "Vmax: " << Vmax 

             << "Hmax: " << Hmax << "\n";   }};

int main() {

    Cstudent_HZ* R1 = new Cstudent_HZ(1000, 500, 10, 50, 20000);

    R1->calculate_fly();

    R1->output();

    cout << "\n";




    Cstudent_HZ R2 = *R1;

    delete R1;

    R2.output();

    cout << "\n";




    Cstudent_HZ* robot[2];

    robot[0] = new Cstudent_HZ(2000, 1000, 15, 60, 40000);

    robot[1] = new Cstudent_HZ(500, 200, 5, 40, 10000);




    robot[0]->calculate_fly();

    robot[0]->output();

    cout << "\n";

    delete robot[0];




    robot[1]->calculate_fly();

    robot[1]->output();

    cout << "\n";

    delete robot[1];




    return 0;

}
