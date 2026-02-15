#include "enigma.h"
#include "Rotor.h"
#include "Utils.h"

int main() {
    // El enunciado usa Rotor1/2/3.txt; mantenemos fallback a nombres en minúscula.
    Rotor r1 = loadRotorSmart("Rotor1.txt", "rotor1.txt");
    Rotor r2 = loadRotorSmart("Rotor2.txt", "rotor2.txt");
    Rotor r3 = loadRotorSmart("Rotor3.txt", "rotor3.txt");

    int pos1 = 0, pos2 = 0, pos3 = 0;

    // Mostramos menú inicial y cogemos la entrada que el usuario selecciona
    mostrarMenu();
    int opcion;
    cin >> opcion;

    while (opcion != 4) {

        // Opcion 1: Cifrar mensaje
        if (opcion == 1) {
            // Inicializamos los rotores
            pedirPosicionesIniciales(pos1, pos2, pos3);
            r1.position = pos1;
            r2.position = pos2;
            r3.position = pos3;

            // Recibimos por el canal estandar de entrada el texto a cifrar
            string mensaje;
            cout << "Escribe el mensaje que quieres cifrar: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, mensaje);

            // Nos aseguramos con prepararMensaje() de que todas las letras sean mayusculas para su posterior tratamiento 
            string limpio = prepararMensaje(mensaje);

            // Mostramos texto de Missatge.txt por pantalla, si no es posible salimos con un error
            if (!saveTextFile("Missatge.txt", limpio + "\n")) {
                cerr << "[ERROR] No se pudo escribir Missatge.txt\n";
                exit(1);
            }
            else {
                mostrarMensaje("Missatge.txt", limpio);
            }

            Rotor temp1 = r1;
            Rotor temp2 = r2;
            Rotor temp3 = r3;

            string cifrado = encodeMessage(limpio, temp1, temp2, temp3);

            cout << "Mensaje cifrado: " << cifrado << "\n";

            if (!saveTextFile("xifrat.txt", prepareMessageToSaveOnFile(cifrado) + "\n")) {
                cerr << "[ERROR] No se pudo escribir xifrat.txt\n";
                exit(1);
            }

            mostrarMensaje("xifrat.txt", cifrado);

        }
        // Opcion 2: Descrifrar un mensaje
        else if (opcion == 2) { 
            // Pedimos los parametros necesarios para descrifrar
            pedirPosicionesIniciales(pos1, pos2, pos3);
            r1.position = pos1;
            r2.position = pos2;
            r3.position = pos3;

            // Recibimos el mensaje a descifrar por el canal de entrada estandar
            string mensaje;
            cout << "Escribe el mensaje que quieres descifrar: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, mensaje);

            // Nos aseguramos que sea válido (igual que en la opcion uno hacemos uso de prepararMensaje() )
            string limpio = prepararMensaje(mensaje);

            // Asignamos rotores temporales para la funcion decodeMessage ya que estos cambiaran su valor en tiempo de ejecucion
            Rotor temp1 = r1;
            Rotor temp2 = r2;
            Rotor temp3 = r3;
            // Desciframos
            string descifrado = decodeMessage(limpio, temp1, temp2, temp3);

            cout << "Mensaje descifrado: " << descifrado << "\n";

            // desxifrat.txt debe ir sin espacios
            if (!saveTextFile("desxifrat.txt", descifrado + "\n")) {
                cerr << "[ERROR] No se pudo escribir desxifrat.txt\n";
                exit(1);
            }

            mostrarMensaje("desxifrat.txt", descifrado);

        }
        // Opcion 3: Editamos los rotores
        else if (opcion == 3) {

            cout << "¿Que rotor quieres editar? (1/2/3): ";

            // Cogemos el rotor a editar
            int num_rotor;
            cin >> num_rotor;
            if (num_rotor < 1 or num_rotor > 3) {
                cerr << "[ERROR] Rotor invalido.\n";
                exit(1);
            }

            // Cogemos la nueva permutación y nos aseguramos de que sea válida, sino saltará error
            cout << "Introduce la nueva permutacion (26 letras A-Z sin repetir): ";
            string wiringIn;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, wiringIn);
            string wiring = prepararMensaje(wiringIn);

            if (!isValidPermutation(wiring)) {
                cerr << "[ERROR] Permutacion invalida. Deben ser 26 letras A-Z sin repetir.\n";
                exit(1);
            }

            // Mantener notch actual; si el fichero no lo tenía, será 'Z'
            Rotor* target;
            string fname;
            if (num_rotor == 1) {
                target = &r1;
                fname = "Rotor1.txt";
            }
            else if (num_rotor == 2) {
                target = &r2;
                fname = "Rotor2.txt";
            }
            else {
                target = &r3;
                fname = "Rotor3.txt";
            }

            if (!saveRotorToFile(fname, wiring, target->notch)) {
                cerr << "[ERROR] No se pudo guardar " << fname << "\n";
                exit(1);
            }

            target->wiring = wiring;
            cout << "[OK] Rotor actualizado en " << fname << "\n";

        }
        // Opcion 4: Salir
        else if (opcion == 4) {
            cout << "Saliendo...\n";
        }
        // Si opcion no esta entre 1 y 4 incluidos, es inválido y continua la ejecución del menu de entrada
        else {
            cout << "[ERROR] Opción inválida.\n";
        }

        // Volvemos a la pantalla de inicio a la espera de otra opcion  
        mostrarMenu();
        cin >> opcion;

    }

    return 0;
}


