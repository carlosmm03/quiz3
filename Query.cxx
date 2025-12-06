#include "Query.h"
#include "Estudiante.h"
#include "Calificacion.h"
#include "Carrera.h"
#include "Asignatura.h"
#include "CicloProfesional.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <utility>

Codigo Estudiante::carrera() const {
    return carrera_;
}

int Query::q0() {
    const std::vector<Estudiante>& estudiantes = Estudiante::tabla();
    const std::vector<Calificacion>& calificaciones = Calificacion::tabla();
    const std::vector<Carrera>& carreras = Carrera::tabla();

    std::string claveElectronica;
    for (size_t i = 0; i < carreras.size(); i++) {
        Carrera carrera = carreras[i];
        if (carrera.descripcion() == "Ingeniería Electrónica") {
            claveElectronica = carrera.clave().str();
            break;
        }
    }

    std::set<std::string> estudiantesActivos2044;
    for (size_t i = 0; i < estudiantes.size(); i++) {
        Estudiante est = estudiantes[i];
        if (est.carrera().str() == claveElectronica && est.activo()) {
            estudiantesActivos2044.insert(est.carnet().str());
        }
    }

    std::map<std::string, std::pair<int, int>> promedios;
    for (size_t i = 0; i < calificaciones.size(); i++) {
        Calificacion cal = calificaciones[i];
        std::string carnet = cal.carnet().str();
        if (cal.year() == 2044 && estudiantesActivos2044.find(carnet) != estudiantesActivos2044.end()) {
            promedios[carnet].first += cal.nota();
            promedios[carnet].second++;
        }
    }

    double sumaPromedios = 0.0;
    int contador = 0;
    for (const auto& pair : promedios) {
        sumaPromedios += static_cast<double>(pair.second.first) / pair.second.second;
        contador++;
    }

    double resultado = 0.0;
    if (contador > 0) {
        resultado = sumaPromedios / contador;
    }
    printf("%.2f\n", resultado);
    return EXIT_SUCCESS;
}

int Query::q1() {
    const std::vector<Estudiante>& estudiantes = Estudiante::tabla();
    const std::vector<Carrera>& carreras = Carrera::tabla();

    std::set<std::string> carrerasObjetivo;
    for (size_t i = 0; i < carreras.size(); i++) {
        Carrera carrera = carreras[i];
        std::string desc = carrera.descripcion();
        if (desc == "Ingeniería de Computación" || desc == "Ingeniería Electrónica") {
            carrerasObjetivo.insert(carrera.clave().str());
        }
    }

    int contador = 0;
    for (size_t i = 0; i < estudiantes.size(); i++) {
        Estudiante est = estudiantes[i];
        if (est.graduado() && carrerasObjetivo.find(est.carrera().str()) != carrerasObjetivo.end()) {
            contador++;
        }
    }

    printf("%d\n", contador);
    return EXIT_SUCCESS;
}

int Query::q2() {
    const std::vector<Asignatura>& asignaturas = Asignatura::tabla();
    
    std::vector<Asignatura> resultado;
    for (size_t i = 0; i < asignaturas.size(); i++) {
        Asignatura asig = asignaturas[i];
        if (asig.departamento().str() == "CI") {
            resultado.push_back(asig);
        }
    }
    
    for (size_t i = 0; i < resultado.size(); i++) {
        Asignatura asig = resultado[i];
        printf("%s: %s\n", asig.codigo().str().c_str(), asig.descripcion().c_str());
    }
    
    return EXIT_SUCCESS;
}

int Query::q3() {
    const std::vector<Estudiante>& estudiantes = Estudiante::tabla();
    const std::vector<Calificacion>& calificaciones = Calificacion::tabla();

    std::set<std::string> pasoMatematicasVII;
    std::set<std::string> pasoFisicaICon4;

    for (size_t i = 0; i < calificaciones.size(); i++) {
        Calificacion cal = calificaciones[i];
        std::string asignatura = cal.asignatura().str();
        int nota = cal.nota();
        
        if (asignatura == "MA3111" && nota >= 1) {
            pasoMatematicasVII.insert(cal.carnet().str());
        }
        if (asignatura == "FS1111" && nota >= 4) {
            pasoFisicaICon4.insert(cal.carnet().str());
        }
    }

    std::set<std::string> estudiantesCumplen;
    std::set_intersection(
        pasoMatematicasVII.begin(), pasoMatematicasVII.end(),
        pasoFisicaICon4.begin(), pasoFisicaICon4.end(),
        std::inserter(estudiantesCumplen, estudiantesCumplen.begin())
    );

    std::vector<Estudiante> resultado;
    for (size_t i = 0; i < estudiantes.size(); i++) {
        Estudiante est = estudiantes[i];
        if (est.activo() && estudiantesCumplen.find(est.carnet().str()) != estudiantesCumplen.end()) {
            resultado.push_back(est);
        }
    }

    for (size_t i = 0; i < resultado.size(); i++) {
        Estudiante est = resultado[i];
        printf("%s: %s\n", est.carnet().str().c_str(), est.nombre().c_str());
    }

    return EXIT_SUCCESS;
}

int Query::q4() {
    const std::vector<Estudiante>& estudiantes = Estudiante::tabla();
    const std::vector<Calificacion>& calificaciones = Calificacion::tabla();
    const std::vector<Carrera>& carreras = Carrera::tabla();
    const std::vector<Asignatura>& asignaturas = Asignatura::tabla();

    std::string claveElectronica;
    for (size_t i = 0; i < carreras.size(); i++) {
        Carrera carrera = carreras[i];
        if (carrera.descripcion() == "Ingeniería Electrónica") {
            claveElectronica = carrera.clave().str();
            break;
        }
    }

    std::set<std::string> tomoMatematicasIV;
    for (size_t i = 0; i < calificaciones.size(); i++) {
        Calificacion cal = calificaciones[i];
        if (cal.asignatura().str() == "MA2115" && cal.year() <= 2046 && cal.nota() >= 1) {
            tomoMatematicasIV.insert(cal.carnet().str());
        }
    }

    std::map<std::string, std::set<std::string>> asignaturasAprobadas;
    std::map<std::string, int> ucPorEstudiante;

    for (size_t i = 0; i < calificaciones.size(); i++) {
        Calificacion cal = calificaciones[i];
        std::string carnet = cal.carnet().str();
        
        if (cal.year() <= 2046 && cal.nota() >= 1) {
            if (asignaturasAprobadas[carnet].insert(cal.asignatura().str()).second) {
                for (size_t j = 0; j < asignaturas.size(); j++) {
                    Asignatura asig = asignaturas[j];
                    if (asig.codigo().str() == cal.asignatura().str()) {
                        ucPorEstudiante[carnet] += asig.uc();
                        break;
                    }
                }
            }
        }
    }

    std::vector<std::pair<std::string, int>> resultado;
    for (size_t i = 0; i < estudiantes.size(); i++) {
        Estudiante est = estudiantes[i];
        std::string carnet = est.carnet().str();
        
        if (est.activo() && 
            est.carrera().str() == claveElectronica &&
            tomoMatematicasIV.find(carnet) != tomoMatematicasIV.end() &&
            ucPorEstudiante.find(carnet) != ucPorEstudiante.end()) {
            
            resultado.push_back(std::make_pair(carnet, ucPorEstudiante[carnet]));
        }
    }

    for (size_t i = 0; i < resultado.size(); i++) {
        const auto& pair = resultado[i];
        printf("%s: %d\n", pair.first.c_str(), pair.second);
    }

    return EXIT_SUCCESS;
}