#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int NUM_STUDENTS = 6;
const int NUM_SUBJECTS = 4;
const float PASS_GRADE = 3.0f;

struct Student {
    int code;
    string name;
};

int main() {
    // ---- Datos de prueba (no interactivo) ----
    Student students[NUM_STUDENTS] = {
        {1001, "Ana_Gomez"},
        {1002, "Juan_Perez"},
        {1003, "Sara_Palacio"},
        {1004, "Andres_Rojas"},
        {1005, "Camila_Torres"},
        {1006, "David_Ramirez"}
    };

    string subjects[NUM_SUBJECTS] = {
        "Matematicas_Discretas",
        "Fundamentos_de_Programacion",
        "Competencias_Digitales",
        "Teoria_General_de_Sistemas"
    };

    // Matriz de inscripciones (true si el estudiante i inscribe la asignatura j)
    bool enrolled[NUM_STUDENTS][NUM_SUBJECTS] = {
        //  MD     FP     CD     TGS
        {   true,  true,  true,  false }, // Ana
        {   false, true,  false, true  }, // Juan
        {   true,  true,  true,  true  }, // Sara
        {   false, false, true,  false }, // Andres
        {   true,  false, false, true  }, // Camila
        {   false, true,  true,  false }  // David
    };

    // Matriz de notas (si no está inscrito, el valor se ignora)
    float grades[NUM_STUDENTS][NUM_SUBJECTS] = {
        //  MD    FP    CD    TGS
        {   4.0f, 3.2f, 2.8f, 0.0f },  // Ana
        {   0.0f, 2.9f, 0.0f, 3.4f },  // Juan
        {   4.8f, 4.5f, 4.9f, 4.2f },  // Sara
        {   0.0f, 0.0f, 2.5f, 0.0f },  // Andres
        {   3.0f, 0.0f, 0.0f, 3.7f },  // Camila
        {   0.0f, 3.9f, 4.1f, 0.0f }   // David
    };

    cout << fixed << setprecision(2);
    cout << "=== Resumen (Datos de prueba) ===\n";
    for (int i = 0; i < NUM_STUDENTS; ++i) {
        cout << "Estudiante: " << students[i].name << " (cod " << students[i].code << ")\n";
        float sum = 0.0f; int count = 0;
        bool any = false;
        for (int j = 0; j < NUM_SUBJECTS; ++j) {
            if (enrolled[i][j]) {
                any = true;
                sum += grades[i][j];
                ++count;
                cout << "  - " << subjects[j] << ": " << grades[i][j]
                     << (grades[i][j] >= PASS_GRADE ? " (Aprobado)" : " (Reprobado)") << "\n";
            }
        }
        if (!any) {
            cout << "  * Sin asignaturas inscritas\n";
        } else {
            cout << "  Promedio: " << (sum / count) << "\n";
        }
    }

    // (Opcional) Hallar mejor/peor promedio
    float bestAvg = -1.0f; int bestIdx = -1;
    float worstAvg = 1e9; int worstIdx = -1;
    for (int i = 0; i < NUM_STUDENTS; ++i) {
        float sum = 0.0f; int count = 0;
        for (int j = 0; j < NUM_SUBJECTS; ++j) {
            if (enrolled[i][j]) { sum += grades[i][j]; ++count; }
        }
        if (count > 0) {
            float avg = sum / count;
            if (avg > bestAvg) { bestAvg = avg; bestIdx = i; }
            if (avg < worstAvg) { worstAvg = avg; worstIdx = i; }
        }
    }
    cout << "\nMejor promedio: " << students[bestIdx].name << " (" << bestAvg << ")\n";
    cout << "Peor promedio: " << students[worstIdx].name << " (" << worstAvg << ")\n";

    return 0;
}
