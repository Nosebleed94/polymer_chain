#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

struct Vec3 {
    double x;
    double y;
    double z;
};

struct Particle {
    Vec3 pos;
    Vec3 vel;
    Vec3 acc;
    Vec3 acc_old;
    Vec3 force;
};

Vec3 subtract(Particle a, Particle b) {
    Vec3 result;
    result.x = b.pos.x - a.pos.x;
    result.y = b.pos.y - a.pos.y;
    result.z = b.pos.z - a.pos.z;
    return result;
}

double length(Vec3 a) {
    return sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
}

Vec3 normalize(Vec3 a) {
    Vec3 result;
    double l = length(a);
    if (l > 1e-12) {
        result.x = a.x / l;
        result.y = a.y / l;
        result.z = a.z / l;
    } else {
        result.x = result.y = result.z = 0.0;
}
    return result;
}

double Force(double len_0, double len, double k) {
    return k * (len - len_0);
}

void force_on_i(Particle &a, Particle &b, double k, double r0) {
    Vec3 dir = normalize(subtract(a, b));
    double len = length(subtract(a, b));
    double force = k * (len - r0);

    a.force.x += force * dir.x;
    a.force.y += force * dir.y;
    a.force.z += force * dir.z;

    b.force.x -= force * dir.x;
    b.force.y -= force * dir.y;
    b.force.z -= force * dir.z;
}

void compute_forces(std::vector<Particle>& particles, double k, double r0) {
    int n = particles.size();

    for (int i = 0; i < n; i++) {
        particles[i].force = Vec3{0.0, 0.0, 0.0};
    }

    for (int i = 0; i < n - 1; i++) {
        force_on_i(particles[i], particles[i + 1], k, r0);
    }
}

void velocity_verlet_step(std::vector<Particle>& particles, double dt, double k, double r0) {

    for (int i = 0; i < particles.size(); i++) {
        particles[i].acc_old.x = particles[i].force.x;
        particles[i].acc_old.y = particles[i].force.y;
        particles[i].acc_old.z = particles[i].force.z;
    }
        
    for (int i = 0; i < particles.size(); i++) {
        particles[i].pos.x += particles[i].vel.x * dt + 0.5 * particles[i].acc_old.x * dt * dt;
        particles[i].pos.y += particles[i].vel.y * dt + 0.5 * particles[i].acc_old.y * dt * dt;
        particles[i].pos.z += particles[i].vel.z * dt + 0.5 * particles[i].acc_old.z * dt * dt;
    }

    compute_forces(particles, k, r0);

    for (int i = 0; i < particles.size(); i++) {
        particles[i].acc.x = particles[i].force.x;
        particles[i].acc.y = particles[i].force.y;
        particles[i].acc.z = particles[i].force.z;
    }

    for (int i = 0; i < particles.size(); i++) {
        particles[i].vel.x += 0.5 * (particles[i].acc_old.x + particles[i].acc.x) * dt;
        particles[i].vel.y += 0.5 * (particles[i].acc_old.y + particles[i].acc.y) * dt;
        particles[i].vel.z += 0.5 * (particles[i].acc.z + particles[i].acc.z) * dt;
    }
}

int main() {
    int N = 15;
    const double k = 1000.0;     
    const double dt = 0.001;   
    const double r0 = 1.0;
    const int steps = 10000;     
    const int save_every = 10;

    std::vector<Particle> particles(N);

    for (int i = 0; i < N; ++i) {
        particles[i].pos = Vec3{i * r0, 0.0, 0.0};
        particles[i].vel = Vec3{0.0, 0.0, 0.0};
        particles[i].force = Vec3{0.0, 0.0, 0.0};
        particles[i].acc = Vec3{0.0, 0.0, 0.0};
        particles[i].acc_old = Vec3{0.0, 0.0, 0.0};
    }

    // Возмущение
    particles[N/2].pos.y += 1.5;
    particles[0].vel.x = 1.0; 
    compute_forces(particles, k, r0);

    std::ofstream traj("trajectory.xyz");

    for (int step = 0; step < steps; ++step) {
        velocity_verlet_step(particles, dt, k, r0);

        if (step % save_every == 0) {
            traj << N << "\n";
            traj << "Step " << step << "\n";
            for (const auto& p : particles) {
                traj << "C " << p.pos.x << " " << p.pos.y << " " << p.pos.z << "\n";
            }
        }
    }

    traj.close();
    std::cout << "Симуляция завершена. Траектория сохранена в trajectory.xyz\n";
    return 0;
}