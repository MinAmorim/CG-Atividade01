#include "color.h"
#include "vec3.h"
#include "ray.h"
#include <iostream>

bool hit_sphere(const point3& center, double radius, const ray& r) {
    vec3 oc = r.origin() - center;
    auto a = dot(r.direction(), r.direction());
    auto b = 2.0 * dot(oc, r.direction());
    auto c = dot(oc, oc) - radius*radius;
    auto discriminant = b*b - 4*a*c;
    return (discriminant >= 0);
}

int main() {
    double wJanela = 2.0;
    double hJanela = 2.0;
    double dJanela = 1.0;

    point3 olho(0, 0, 0);

    
    double rEsfera = 0.5;
    point3 centroEsfera(0, 0, -(dJanela + rEsfera + 0.5));
    color esfColor(1, 0, 0);

    
    color bgColor(100.0/255.0, 100.0/255.0, 100.0/255.0);

    
    int nCol = 512;
    int nLin = 512;

    double Dx = wJanela / nCol;
    double Dy = hJanela / nLin;

    
    std::cout << "P3\n" << nCol << ' ' << nLin << "\n255\n";

    for (int l = 0; l < nLin; l++) {
        for (int c = 0; c < nCol; c++) {
            double x = -wJanela/2.0 + Dx/2.0 + c*Dx;
            double y =  hJanela/2.0 - Dy/2.0 - l*Dy;
            point3 pontoJanela(x, y, -dJanela);

            ray r(olho, pontoJanela - olho);
            color pixel_color;

            if (hit_sphere(centroEsfera, rEsfera, r))
                pixel_color = esfColor;
            else
                pixel_color = bgColor;

            write_color(std::cout, pixel_color);
        }
    }
}
