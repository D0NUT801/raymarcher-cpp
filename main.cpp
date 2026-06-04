/* 
for windows:
- gcc test.cpp -lstdc++ && a >> out.ppm
for linux:
- g++ test.cpp && ./a.out > out.ppm
*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <chrono>
#include <float.h>
int w = 640;
int h = 480;
int NOS =     100000;
double mhd = 0.00001;
double Mhd = 1000.0;
double th2 = 45;
double th1 = -45;
class color {
    public:
        double r,g,b;
        color(double red, double green, double blue) {
            r = red;
            g = green;
            b = blue;
        }
        color() {
            r = 0;
            g = 0;
            b = 0;
        }
};

class vec3d {
    public:
        double x,y,z;

        vec3d() {
            x = 0;
            y = 0;
            z = 0;
        }

        vec3d(double X, double Y, double Z) {
            x = X;
            y = Y;
            z = Z;
        }

        double meg2() {
            return this->x*this->x + this->y*this->y + this->z*this->z;
        }

        double DOT(vec3d u) {
            return this->x*u.x + this->y*u.y + this->z*u.z;
        }

        vec3d NORMILIZE() {
            vec3d res(this->x,this->y,this->z);
            return res/sqrt(res.meg2());
        }

        vec3d CROSS(vec3d u) {
            vec3d res;
            res.x = this->y * u.z - this->z * u.y;
            res.y = this->z * u.x - this->x * u.z;
            res.z = this->x * u.y - this->y * u.x;
            return res;
        }
        
        vec3d operator+(vec3d u) {
            vec3d res;
            res.x = this->x + u.x;
            res.y = this->y + u.y;
            res.z = this->z + u.z;
            return res;
        }
        
        vec3d operator-(vec3d u) {
            vec3d res;
            res.x = this->x - u.x;
            res.y = this->y - u.y;
            res.z = this->z - u.z;
            return res;
        }
        
        vec3d operator*(double u) {
            vec3d res;
            res.x = this->x * u;
            res.y = this->y * u;
            res.z = this->z * u;
            return res;
        }
        
        vec3d operator/(double u) {
            vec3d res;
            res.x = this->x / u;
            res.y = this->y / u;
            res.z = this->z / u;
            return res;
        }
};

class obj {
    public:
        double dist; color col; int checker;
        obj(double d, int ChecherBoard, double red, double green, double blue) {
            dist = d;
            checker = ChecherBoard;
            col.r = red;
            col.g = green;
            col.b = blue;
        }
        obj() {
            dist  = 0;
            checker = 0;
            col.r = 0;
            col.g = 0;
            col.b = 0;
        }
};


obj SFT(int ChecherBoard, color c, vec3d p) {
    double r = 1;
    obj res;
    res.dist = (p.x*p.x + p.y*p.y + p.z*p.z)-r*r;
    res.col = c;
    res.checker = ChecherBoard;
    return res;
}

obj DFT(int ChecherBoard, color c, vec3d p) {
    double radius = 2;
    double thickness = 1;
    obj res;
    res.dist = sqrt((sqrt(p.x*p.x + p.z*p.z) - radius)*(sqrt(p.x*p.x + p.z*p.z) - radius) + p.y*p.y) - thickness;
    res.col = c;
    res.checker = ChecherBoard;
    return res;
}

obj DFYAP(int ChecherBoard, color c, vec3d p) {
    obj res;
    res.dist = -p.z + 1.0;
    res.col = c;
    res.checker = ChecherBoard;
    return res;
}

obj DFTt(int ChecherBoard, color c, vec3d p) {
    double radius = 2;
    double thickness = 1.1;
    obj res;
    if (p.y<=-0.5) {
        res.dist = sqrt((sqrt(p.x*p.x + p.z*p.z) - radius)*(sqrt(p.x*p.x + p.z*p.z) - radius) + p.y*p.y) - thickness;
    } else {
        res.dist = DBL_MAX;
    }
    res.col = c;
    res.checker = ChecherBoard;
    return res;
}

obj sdf(vec3d p) {
    double th2 = -45;
    double th1 = -45;
    double th12 = (th1)*M_PI/180;
    double th22 = (th2)*M_PI/180;
    //diff = 1;
    // base color 219, 171, 92
    // galzè      251, 181, 205
    double x = p.x;
    double y = p.y;
    double z = p.z;
    obj base = DFT(0,color(219/255.0,171/255.0,92/255.0),vec3d(x*cos(th12) + z*sin(th12),y*cos(th22) - (- x*sin(th12) + z*cos(th12))*sin(th22),y*sin(th22) + (- x*sin(th12) + z*cos(th12))*cos(th22)));
    obj glaze = DFTt(0,color(251/255.0,181/255.0,205/255.0),vec3d(x*cos(th12) + z*sin(th12),y*cos(th22) - (- x*sin(th12) + z*cos(th12))*sin(th22),y*sin(th22) + (- x*sin(th12) + z*cos(th12))*cos(th22)));
    obj pln = DFYAP(1, color(0,0,0), p);
    return ((glaze.dist<=base.dist)? ((glaze.dist<=pln.dist)? glaze : pln) : ((pln.dist<=base.dist)? pln : base));
}

vec3d normalV(vec3d p) {
    double ofst = 0.00001;
    vec3d g(
        sdf(vec3d(p.x+ofst,p.y,p.z)).dist-sdf(vec3d(p.x-ofst,p.y,p.z)).dist,
        sdf(vec3d(p.x,p.y+ofst,p.z)).dist-sdf(vec3d(p.x,p.y-ofst,p.z)).dist,
        sdf(vec3d(p.x,p.y,p.z+ofst)).dist-sdf(vec3d(p.x,p.y,p.z-ofst)).dist
    );
    double norm = sqrt(g.meg2());
    if (norm==0) {
        return vec3d(0,0,0);
    }
    return g/norm;
}

double pln (vec3d p,double a,double b,double c,double d) {
    return p.x*a+p.y*b+p.z*c+d;
}
double frac(double x) {
    return x-floor(x);
}
color rymrch(vec3d rorg,vec3d rdir) {
    vec3d lp(0,10,10);
    double tdt = 0.0;
    vec3d curpoint;
    double dtc = 0.0;
    vec3d normV;
    vec3d dtl;
    double diff = 0;
    double t = 0.5*(rdir.NORMILIZE().y + 1.0);
    for(int i = 0; i<NOS; i++) {
        curpoint = rorg + rdir*tdt;
        obj o = sdf(curpoint);
        dtc = o.dist;
        if (dtc<=mhd) {
            normV = normalV(curpoint);
            dtl = curpoint-lp;
            dtl = dtl.NORMILIZE();
            diff = normV.DOT(dtl);
            diff = 0.5+0.5*diff;
            if (o.checker == 0) {
                return color(
                    diff*o.col.r,
                    diff*o.col.g,
                    diff*o.col.b
                );
            } else {
                double valid = floor(curpoint.x) + floor(curpoint.y);
                valid = frac(valid/2.0)*2.0;
                return color(
                    diff*valid,
                    diff*valid,
                    diff*valid
                );
            }
        }
        if (tdt > Mhd) {
            return color((1.0-t) + t*0.5, (1.0-t) + t*0.7, (1.0-t) + t*1.0);
        }
        tdt += dtc;
    }
    return color((1.0-t) + t*0.5, (1.0-t) + t*0.7, (1.0-t) + t*1.0);
}

int main() {
    auto start_time = std::chrono::high_resolution_clock::now();
    vec3d rorg(0,0,-5);
    vec3d rdir(0,0,1);
    double ratio = w/h;
    std::cout<<"P3\n"<<w<<" "<<h<<"\n"<<"255"<<"\n";
    for (double y = h-1; y >= 0; --y) {
        //std::cerr << y << "\n";
        for (double x = 0; x < w; ++x) {
            rdir.x = (x-w/2.0)*(ratio/w)*4.0;
            rdir.y = -(y-h/2.0)*(ratio/h)*3.0;
            color c = rymrch(rorg,rdir);
            std::cout << floor(c.r*255) << " " << floor(c.g*255) << " " << floor(c.b*255) << " ";
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto elapsed_time = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();

    std::cerr << "Elapsed time: " << elapsed_time << " microseconds" << std::endl;

    return 0;
}