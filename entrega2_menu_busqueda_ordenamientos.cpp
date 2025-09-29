#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

/*
  Entrega 2 – Menú, búsquedas, ordenamientos y operaciones básicas
  Estudiante: Sara Palacio
  Lenguaje: C++17 (estructuras estáticas)
  Compilación: g++ -std=c++17 entrega2_menu_busqueda_ordenamientos.cpp -o entrega2
*/

const int MAX_STUDENTS = 50;
const int MAX_SUBJECTS = 10;
const float PASS_GRADE = 3.0f; // umbral de aprobación

struct Student {
    int code;
    string name;
};

// ---------------------------- Variables globales (estáticas) ----------------------------
Student students[MAX_STUDENTS];
string subjects[MAX_SUBJECTS];
float grades[MAX_STUDENTS][MAX_SUBJECTS];   // nota si está inscrito; 0 si no
bool enrolled[MAX_STUDENTS][MAX_SUBJECTS];  // inscripción
int numStudents = 0;
int numSubjects = 0;

// ---------------------------- Utilidades de entrada ----------------------------
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int askInt(const string& prompt, int minV, int maxV) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= minV && v <= maxV) { clearInput(); return v; }
        cout << "Entrada inválida. Inténtalo de nuevo.\n";
        clearInput();
    }
}

float askFloat(const string& prompt, float minV, float maxV) {
    float v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= minV && v <= maxV) { clearInput(); return v; }
        cout << "Entrada inválida. Inténtalo de nuevo.\n";
        clearInput();
    }
}

string askLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// ---------------------------- Inicialización ----------------------------
void initMatrices() {
    for (int i = 0; i < MAX_STUDENTS; ++i) {
        for (int j = 0; j < MAX_SUBJECTS; ++j) {
            enrolled[i][j] = false;
            grades[i][j]   = 0.0f;
        }
    }
}

void configureSubjects() {
    numSubjects = askInt("Cantidad de asignaturas (1.."+to_string(MAX_SUBJECTS)+"): ", 1, MAX_SUBJECTS);
    for (int j = 0; j < numSubjects; ++j) {
        string nm = askLine("Nombre de la asignatura "+to_string(j+1)+": ");
        if (nm.empty()) { --j; cout << "Vacío no permitido.\n"; continue; }
        subjects[j] = nm;
    }
    cout << "Asignaturas configuradas correctamente.\n";
}

void seedSampleData() {
    // Define 4 materias y 6 estudiantes con datos de ejemplo
    // Nota: Cambié las asignaturas a las de este semestre 2025-2 :) 
    numSubjects = 4;
    subjects[0] = "Razonamiento Matemático y Analítico";
    subjects[1] = "Estructura de Datos";
    subjects[2] = "TIC: Competencias Digitales";
    subjects[3] = "Pensamiento Creativo";

    numStudents = 6;
    students[0] = {1001, "Ana Gomez"};
    students[1] = {1002, "Juan Perez"};
    students[2] = {1003, "Sara Palacio"};
    students[3] = {1004, "Andres Rojas"};
    students[4] = {1005, "Camila Torres"};
    students[5] = {1006, "David Ramirez"};

    initMatrices();

    // Inscripción y notas
    bool E[6][4] = {
        {true,  true,  true,  false},
        {false, true,  false, true },
        {true,  true,  true,  true },
        {false, false, true,  false},
        {true,  false, false, true },
        {false, true,  true,  false}
    };
    float G[6][4] = {
        {4.0f, 3.2f, 2.8f, 0.0f},
        {0.0f, 2.9f, 0.0f, 3.4f},
        {4.8f, 4.5f, 4.9f, 4.2f},
        {0.0f, 0.0f, 2.5f, 0.0f},
        {3.0f, 0.0f, 0.0f, 3.7f},
        {0.0f, 3.9f, 4.1f, 0.0f}
    };
    for (int i = 0; i < numStudents; ++i) {
        for (int j = 0; j < numSubjects; ++j) {
            enrolled[i][j] = E[i][j];
            grades[i][j]   = G[i][j];
        }
    }
}

// ---------------------------- Búsqueda helpers ----------------------------
int findStudentByCode(int code) {
    for (int i = 0; i < numStudents; ++i) if (students[i].code == code) return i;
    return -1;
}

// ---------------------------- CRUD estudiantes ----------------------------
void insertStudent() {
    if (numStudents >= MAX_STUDENTS) { cout << "No hay cupo para más estudiantes.\n"; return; }
    int code = askInt("Código del estudiante: ", 1, 1000000000);
    if (findStudentByCode(code) != -1) { cout << "Ya existe un estudiante con ese código.\n"; return; }
    string name = askLine("Nombre del estudiante: ");
    if (name.empty()) { cout << "Nombre vacío no permitido.\n"; return; }
    students[numStudents] = {code, name};
    // Inicializa su fila de inscripción/notas
    for (int j = 0; j < numSubjects; ++j) { enrolled[numStudents][j] = false; grades[numStudents][j] = 0.0f; }
    ++numStudents;
    cout << "Estudiante insertado correctamente.\n";
}

void updateStudent() {
    int code = askInt("Código a actualizar: ", 1, 1000000000);
    int idx = findStudentByCode(code);
    if (idx == -1) { cout << "No existe estudiante con ese código.\n"; return; }
    cout << "Actualizando a " << students[idx].name << " (cod " << students[idx].code << ")\n";
    string newName = askLine("Nuevo nombre (dejar vacío para no cambiar): ");
    if (!newName.empty()) students[idx].name = newName;
    int changeCode = askInt("¿Cambiar código? 1=Sí, 0=No: ", 0, 1);
    if (changeCode == 1) {
        int newCode = askInt("Nuevo código: ", 1, 1000000000);
        if (findStudentByCode(newCode) == -1) students[idx].code = newCode;
        else cout << "Ya existe un estudiante con ese nuevo código. No se cambia.\n";
    }
    cout << "Estudiante actualizado.\n";
}

void deleteStudent() {
    int code = askInt("Código a eliminar: ", 1, 1000000000);
    int idx = findStudentByCode(code);
    if (idx == -1) { cout << "No existe estudiante con ese código.\n"; return; }
    cout << "Eliminando a " << students[idx].name << "...\n";

    for (int i = idx; i < numStudents - 1; ++i) {
        students[i] = students[i+1];
        for (int j = 0; j < numSubjects; ++j) {
            enrolled[i][j] = enrolled[i+1][j];
            grades[i][j]   = grades[i+1][j];
        }
    }
    // Limpiar la última fila
    for (int j = 0; j < numSubjects; ++j) { enrolled[numStudents-1][j] = false; grades[numStudents-1][j] = 0.0f; }
    --numStudents;
    cout << "Estudiante eliminado.\n";
}

// ---------------------------- Inscripción y notas ----------------------------
void listSubjects() {
    cout << "Asignaturas (" << numSubjects << "):\n";
    for (int j = 0; j < numSubjects; ++j) cout << "  [" << (j+1) << "] " << subjects[j] << "\n";
}

void enrollStudent() {
    if (numSubjects == 0) { cout << "Primero configura las asignaturas.\n"; return; }
    int code = askInt("Código del estudiante a inscribir: ", 1, 1000000000);
    int i = findStudentByCode(code);
    if (i == -1) { cout << "No existe estudiante.\n"; return; }
    listSubjects();
    int idx = askInt("Índice de asignatura (1.." + to_string(numSubjects) + "): ", 1, numSubjects) - 1;
    enrolled[i][idx] = true;
    cout << "Inscripción realizada.\n";
}

void unenrollStudent() {
    if (numSubjects == 0) { cout << "Primero configura las asignaturas.\n"; return; }
    int code = askInt("Código del estudiante a desinscribir: ", 1, 1000000000);
    int i = findStudentByCode(code);
    if (i == -1) { cout << "No existe estudiante.\n"; return; }
    listSubjects();
    int idx = askInt("Índice de asignatura (1.." + to_string(numSubjects) + "): ", 1, numSubjects) - 1;
    enrolled[i][idx] = false;
    grades[i][idx] = 0.0f;
    cout << "Desinscripción realizada.\n";
}

void setGrade() {
    if (numSubjects == 0) { cout << "Primero configura las asignaturas.\n"; return; }
    int code = askInt("Código del estudiante: ", 1, 1000000000);
    int i = findStudentByCode(code);
    if (i == -1) { cout << "¡Atención! No existe estudiante.\n"; return; }
    listSubjects();
    int idx = askInt("Índice de asignatura (1.." + to_string(numSubjects) + "): ", 1, numSubjects) - 1;
    enrolled[i][idx] = true; // si ajusta nota, se considera inscrito
    float g = askFloat("Nota (0.0..5.0): ", 0.0f, 5.0f);
    grades[i][idx] = g;
    cout << "Nota registrada/actualizada.\n";
}

// ---------------------------- Consultas y listados ----------------------------
float studentAverage(int i, int& countOut) {
    float sum = 0.0f; int cnt = 0;
    for (int j = 0; j < numSubjects; ++j) {
        if (enrolled[i][j]) { sum += grades[i][j]; ++cnt; }
    }
    countOut = cnt;
    if (cnt == 0) return -1.0f;
    return sum / cnt;
}

void printStudentRow(int i) {
    cout << "Estudiante: " << students[i].name << " (cod " << students[i].code << ")\n";
    bool any = false;
    for (int j = 0; j < numSubjects; ++j) {
        if (enrolled[i][j]) {
            any = true;
            cout << "  - " << subjects[j] << ": " << fixed << setprecision(2) << grades[i][j]
                 << (grades[i][j] >= PASS_GRADE ? " (Aprobado)\n" : " (Reprobado)\n");
        }
    }
    int cnt; float avg = studentAverage(i, cnt);
    if (!any) cout << "  * Sin asignaturas inscritas\n";
    else cout << "  Promedio: " << fixed << setprecision(2) << avg << "\n";
}

void consultStudent() {
    int code = askInt("Código del estudiante: ", 1, 1000000000);
    int idx = findStudentByCode(code);
    if (idx == -1) { cout << "No existe estudiante.\n"; return; }
    printStudentRow(idx);
}

void listAllStudents() {
    cout << "\n=== Listado de estudiantes (" << numStudents << ") ===\n";
    for (int i = 0; i < numStudents; ++i) printStudentRow(i);
}

// ---------------------------- Búsquedas ----------------------------
void searchByCode() {
    int code = askInt("Código a buscar: ", 1, 1000000000);
    int idx = findStudentByCode(code);
    if (idx == -1) cout << "No encontrado.\n";
    else printStudentRow(idx);
}

void searchByName() {
    string q = askLine("Texto a buscar en el nombre (subcadena): ");
    int found = 0;
    for (int i = 0; i < numStudents; ++i) {
        string name = students[i].name;
        // Comparación case-insensitive sencilla
        auto tolow = [](char c){ return (char)tolower((unsigned char)c); };
        string n2, q2;
        for (char c: name) n2.push_back(tolow(c));
        for (char c: q)    q2.push_back(tolow(c));
        if (n2.find(q2) != string::npos) {
            printStudentRow(i); ++found;
        }
    }
    if (found == 0) cout << "Sin resultados.\n";
}

// ---------------------------- Ordenamientos (burbuja) ----------------------------
void swapRows(int a, int b) {
    swap(students[a], students[b]);
    for (int j = 0; j < numSubjects; ++j) {
        swap(enrolled[a][j], enrolled[b][j]);
        swap(grades[a][j], grades[b][j]);
    }
}

void sortByCodeAsc() {
    for (int i = 0; i < numStudents - 1; ++i) {
        for (int k = 0; k < numStudents - i - 1; ++k) {
            if (students[k].code > students[k+1].code) swapRows(k, k+1);
        }
    }
    cout << "Ordenado por código ascendente.\n";
}

void sortByNameAsc() {
    for (int i = 0; i < numStudents - 1; ++i) {
        for (int k = 0; k < numStudents - i - 1; ++k) {
            if (students[k].name > students[k+1].name) swapRows(k, k+1);
        }
    }
    cout << "Ordenado por nombre ascendente.\n";
}

void sortByAverageDesc() {
    // Burbuja por promedio (desc), promediando sobre materias inscritas
    for (int i = 0; i < numStudents - 1; ++i) {
        for (int k = 0; k < numStudents - i - 1; ++k) {
            int c1, c2;
            float a1 = studentAverage(k, c1);
            float a2 = studentAverage(k+1, c2);
            if (a1 < a2) swapRows(k, k+1);
        }
    }
    cout << "Ordenado por promedio (descendente).\n";
}

// ---------------------------- Operaciones: mayor/menor/promedios ----------------------------
void bestWorstAverage() {
    int bestIdx = -1, worstIdx = -1, cnt;
    float bestAvg = -1.0f, worstAvg = 1e9;
    for (int i = 0; i < numStudents; ++i) {
        float avg = studentAverage(i, cnt);
        if (cnt > 0) {
            if (avg > bestAvg) { bestAvg = avg; bestIdx = i; }
            if (avg < worstAvg) { worstAvg = avg; worstIdx = i; }
        }
    }
    if (bestIdx == -1) { cout << "No hay promedios (nadie inscrito).\n"; return; }
    cout << "Mejor promedio: " << students[bestIdx].name << " (" << fixed << setprecision(2) << bestAvg << ")\n";
    cout << "Peor promedio : " << students[worstIdx].name << " (" << fixed << setprecision(2) << worstAvg << ")\n";
}

void subjectAverages() {
    if (numSubjects == 0) { cout << "No hay asignaturas.\n"; return; }
    cout << "Promedios por asignatura:\n";
    for (int j = 0; j < numSubjects; ++j) {
        float sum = 0.0f; int cnt = 0;
        for (int i = 0; i < numStudents; ++i) {
            if (enrolled[i][j]) { sum += grades[i][j]; ++cnt; }
        }
        if (cnt == 0) cout << "  - " << subjects[j] << ": N/A (sin inscritos)\n";
        else cout << "  - " << subjects[j] << ": " << fixed << setprecision(2) << (sum / cnt) << "\n";
    }
}

void globalMaxMinGrade() {
    bool any = false;
    float gmax = -1.0f, gmin = 1e9;
    int imax=-1, jmax=-1, imin=-1, jmin=-1;
    for (int i = 0; i < numStudents; ++i) {
        for (int j = 0; j < numSubjects; ++j) {
            if (enrolled[i][j]) {
                any = true;
                float g = grades[i][j];
                if (g > gmax) { gmax = g; imax = i; jmax = j; }
                if (g < gmin) { gmin = g; imin = i; jmin = j; }
            }
        }
    }
    if (!any) { cout << "No hay notas cargadas.\n"; return; }
    cout << "Nota máxima: " << fixed << setprecision(2) << gmax
         << " (" << students[imax].name << ", " << subjects[jmax] << ")\n";
    cout << "Nota mínima: " << fixed << setprecision(2) << gmin
         << " (" << students[imin].name << ", " << subjects[jmin] << ")\n";
}

void approvedFailedBySubject() {
    if (numSubjects == 0) { cout << "No hay asignaturas.\n"; return; }
    cout << "Aprobados/Reprobados por asignatura (umbral " << PASS_GRADE << "):\n";
    for (int j = 0; j < numSubjects; ++j) {
        int ap=0, rp=0;
        for (int i = 0; i < numStudents; ++i) {
            if (enrolled[i][j]) {
                if (grades[i][j] >= PASS_GRADE) ++ap; else ++rp;
            }
        }
        cout << "  - " << subjects[j] << " → Aprobados: " << ap << ", Reprobados: " << rp << "\n";
    }
}

// ---------------------------- Menús ----------------------------
void menuSearchSort() {
    while (true) {
        cout << "\n--- Búsquedas y Ordenamientos ---\n"
             << "1) Buscar por código\n"
             << "2) Buscar por nombre (subcadena)\n"
             << "3) Ordenar por código (asc)\n"
             << "4) Ordenar por nombre (asc)\n"
             << "5) Ordenar por promedio (desc)\n"
             << "0) Volver\n";
        int op = askInt("Opción: ", 0, 5);
        if (op == 0) return;
        switch (op) {
            case 1: searchByCode(); break;
            case 2: searchByName(); break;
            case 3: sortByCodeAsc(); break;
            case 4: sortByNameAsc(); break;
            case 5: sortByAverageDesc(); break;
        }
    }
}

void menuOperations() {
    while (true) {
        cout << "\n--- Operaciones (mayor, menor, promedios) ---\n"
             << "1) Mejor/Peor promedio por estudiante\n"
             << "2) Promedio por asignatura\n"
             << "3) Nota máxima/mínima global\n"
             << "4) Aprobados/Reprobados por asignatura\n"
             << "0) Volver\n";
        int op = askInt("Opción: ", 0, 4);
        if (op == 0) return;
        switch (op) {
            case 1: bestWorstAverage(); break;
            case 2: subjectAverages(); break;
            case 3: globalMaxMinGrade(); break;
            case 4: approvedFailedBySubject(); break;
        }
    }
}

void menuCRUD() {
    while (true) {
        cout << "\n--- CRUD Estudiantes ---\n"
             << "1) Insertar estudiante\n"
             << "2) Actualizar estudiante\n"
             << "3) Eliminar estudiante\n"
             << "4) Consultar estudiante\n"
             << "5) Listar todos\n"
             << "0) Volver\n";
        int op = askInt("Opción: ", 0, 5);
        if (op == 0) return;
        switch (op) {
            case 1: insertStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: consultStudent(); break;
            case 5: listAllStudents(); break;
        }
    }
}

void menuEnrollment() {
    while (true) {
        cout << "\n--- Inscripciones y Notas ---\n"
             << "1) Inscribir estudiante en asignatura\n"
             << "2) Desinscribir estudiante de asignatura\n"
             << "3) Registrar/actualizar nota\n"
             << "0) Volver\n";
        int op = askInt("Opción: ", 0, 3);
        if (op == 0) return;
        switch (op) {
            case 1: enrollStudent(); break;
            case 2: unenrollStudent(); break;
            case 3: setGrade(); break;
        }
    }
}

// ---------------------------- Menú principal ----------------------------
void mainMenu() {
    while (true) {
        cout << "\n========== Sistema académico (ESTÁTICO) ==========\n"
             << "Estudiantes: " << numStudents << " | Asignaturas: " << numSubjects << "\n"
             << "--------------------------------------------------\n"
             << "1) Configurar asignaturas\n"
             << "2) CRUD de estudiantes\n"
             << "3) Inscripciones y notas\n"
             << "4) Búsquedas y ordenamientos\n"
             << "5) Operaciones (mayor, menor, promedios)\n"
             << "6) Listar todos los estudiantes\n"
             << "7) Cargar datos de prueba (semilla)\n"
             << "0) Salir\n";
        int op = askInt("Opción: ", 0, 7);
        if (op == 0) { cout << "Hasta luego.\n"; break; }
        switch (op) {
            case 1: configureSubjects(); break;
            case 2: menuCRUD(); break;
            case 3: menuEnrollment(); break;
            case 4: menuSearchSort(); break;
            case 5: menuOperations(); break;
            case 6: listAllStudents(); break;
            case 7: seedSampleData(); cout << "Datos de prueba cargados.\n"; break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    initMatrices();
    cout << fixed << setprecision(2);
    mainMenu();
    return 0;
}
