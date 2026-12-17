#include "EditorVersionado.h"

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <cassert>

using namespace std;

EditorVersionado::EditorVersionado() {
	_version_actual = 0;			//O(1)
	_versiones = {{0,true,"",""}};	//O(1)
	_textos_guardados = {{}}; 		//O(1)
	//Complejidad: O(1)
}

int EditorVersionado::longitud() const {
	return _palabras.size();	//O(1)
	//Complejidad: O(1)
}

EditorVersionado EditorVersionado::crear_con_texto(const string &texto) {
    EditorVersionado res; //O(1)

    stringstream ts(texto); //O(P)
    string palabra; //O(1)
    while (ts >> palabra) res.insertar_palabra(palabra, res.longitud()); //O(P)*O(P+V)

    return res; //O(1)
    //Complejidad:O(1)+O(P)+O(1)+O(P*(P+V))+O(1)
    //Complejidad: O(P^2+P*V))
}

const string& EditorVersionado::palabra_en(int pos) const {
	return _palabras[pos]; //O(1)
	//Complejidad: O(1)
}

void EditorVersionado::olvidar_version(const string & nombre) {

	int version = _versiones_con_nombre[nombre]; // O(log V)
	//se elimina el nombre de las estructuras donde se usa
	_versiones[version].nombre=""; // O(1)
	_versiones_con_nombre.erase(nombre); // O(log V)
	_nombres_versiones.erase(nombre); // O(log V)
	//Complejidad: O(log V)
}

void EditorVersionado::insertar_palabra(const string& palabra, int pos) {
    
    _palabras.push_back(""); // O(1)

    int i = _palabras.size()-1; // O(1)

    // dejo libre la posicion pos para insertar la palabra
    while (i > pos) { // O(P)
        _palabras[i] = _palabras[i-1]; // O(1)
        i--; // O(1)
    }

    _palabras[pos] = palabra; // O(1)

    // elimino las versiones posteriores a la actual
    while (_versiones.size() > _version_actual + 1) { // O(V)
        // Si la versión tiene nombre
        if (!_versiones.back().nombre.empty()) {
            string nombre = _versiones.back().nombre;

            _versiones_con_nombre.erase(nombre); // O(log V)
            _nombres_versiones.erase(nombre);     // O(log V)
        }
        _versiones.pop_back(); // O(1)
        _textos_guardados.pop_back(); // O(1)

    }

    // creo la nueva versión
    version nueva_version = {pos, true, palabra, ""}; // O(1)
    _versiones.push_back(nueva_version); // O(1)
    _textos_guardados.push_back({}); // O(1)

    _version_actual++; // O(1)
    //Complejidad: O(1)+O(P)+O(V*log(V))+O(1)=O(P+V*log(V))
    //Compljidad: O(P+V*log(V)) 
}

void EditorVersionado::borrar_palabra(int pos) {
    // guardo palabra que voy a borrar
    string palabra_borrada = _palabras[pos]; // O(1)

    int i = pos; // O(1)

    // muevo las palabras hacia la izquierda
    while (i < _palabras.size()-1) { // O(P)
        _palabras[i] = _palabras[i+1]; // O(1)
        i++; // O(1)
    }

    _palabras.pop_back(); // O(1)

    // elimino las versiones posteriores a la actual
    while (_versiones.size() > _version_actual + 1) { // O(V)
        // Si la versión tiene nombre
        if (!_versiones.back().nombre.empty()) {
            string nombre = _versiones.back().nombre;

            _versiones_con_nombre.erase(nombre); // O(log V)
            _nombres_versiones.erase(nombre);     // O(log V)
        }
        _versiones.pop_back(); // O(1)
        _textos_guardados.pop_back(); // O(1)
    }

    // creo la nueva versión
    version nueva_version = {pos, false, palabra_borrada, ""}; // O(1)
    _versiones.push_back(nueva_version); // O(1)
    _textos_guardados.push_back({}); // O(1)

    _version_actual++; // O(1)
    //Complejidad: O(1)+O(P)+O(V*log(V))+O(1)=O(P+V*log(V))
    //Compljidad: O(P+V*log(V))
}

int EditorVersionado::cantidad_versiones() const {
 return _versiones.size(); //O(1)
 //Complejidad: O(1)
}

int EditorVersionado::version_actual() const {

	return _version_actual;	//O(1),devuelvo referencia a la variable del private.
	//Complejidad: O(1)
}

const set<string> & EditorVersionado::versiones_con_nombre() const {
	return _nombres_versiones; // O(1),devuelvo referencia al set del private.
	//Complejidad: O(1)
}

const string & EditorVersionado::nombre_version_actual() const {
//uso version actual como la posicion, _version_actual ya esta en el private;
//nombre es parte del struct de version.
	return _versiones[_version_actual].nombre; //O(1)
	//Complejidad: O(1)
}

int EditorVersionado::deshacer() { //quiero O(P)
	 int posicion= _versiones[_version_actual].pos; //O(1)
    // Si es insercion, se borra la palabra insertada
	if(_versiones[_version_actual].es_insercion){ //O(1)
        _palabras.erase(_palabras.begin()+posicion); //O(P)
    }else{ // Si es borrado, vuelve a insertar la palabra en su posicion original
        _palabras.insert(_palabras.begin()+posicion,_versiones[_version_actual].palabra); //O(P)
    }
	_version_actual--; //O(1)
    return posicion; //O(1)
	//Complejidad: O(P)
}

int EditorVersionado::rehacer() {  // quiero O(P)
	int posicion = _versiones[_version_actual+1].pos; // O(1)
	// Si la version siguiente es una insercion, se inserta la palabra en el texto actual
	if(_versiones[_version_actual+1].es_insercion){ //O(1)
		_palabras.insert(_palabras.begin()+posicion,_versiones[_version_actual+1].palabra); // O(P)
		} else{ // Si la version siguiente borro una palabra, se borra del texto actual
			_palabras.erase(_palabras.begin()+posicion); //O(P)
		}
	_version_actual++; // O(1)
	return posicion; // O(1)
	//Complejidad: O(P)
}

int EditorVersionado::ir_a_version(int ver) { //ver= id_version va de 0 hasta |_versiones|

	if (ver == _version_actual){
		return _versiones[_version_actual].pos; // O(1)
	}
	//evaluo si tiene o no nombre asignado
	//tiene nombre asignado:
	if (_versiones_con_nombre.find(_versiones[ver].nombre) != _versiones_con_nombre.end()){ //O(log V)
        _palabras= _textos_guardados[ver]; //O(PMAX) porque copia PMAX palabras peor caso
        _version_actual=ver; //actualizo indice O(1)
        return _versiones[_version_actual].pos; //O(1)
    }else{
		//no tiene nombre asignado; de aca sale el *v en la complejidad pedida por los ciclos
		while (_version_actual > ver){
			deshacer(); //retrocedo una version, peor caso O(PMAX)
		}
		while(_version_actual < ver){
			rehacer(); //avanzo una version, peor caso O(PMAX)
		}
	}
	return _versiones[_version_actual].pos; //O(1)

	//Complejidad: O(1)+O(log V)+O(PMAX)+O(1)+O(1) si tenia nombre previo, y O(V)*O(PMAX) si no tenia nombre previo.
    //Complejidad: O(log(V)+PMAX) si tenia nombre previo, y O(PMAX*V) si no tenia nombre previo.
}

int EditorVersionado::ir_a_version_con_nombre(const string & nombre) {
	//quiero entrar al map con el string del nombre y obtener el numero de version 
	int version= _versiones_con_nombre[nombre]; // O(log V +PMAX)
	return ir_a_version(version); // O(log V + PMAX)
	//Complejidad: O(log V + PMAX)
}

void EditorVersionado::nombrar_version_actual(const string & nombre) {

    //... completar , quiero O(log(V) +P) si no tenia nombre
    //y O(log(V)) si ya tenia nombre previo (voy a irme por dos ramas)
    //primero: no tenia nombre --> se le asigna el nombre del parametro, y ahi quiero O(log (V))

    if (_versiones[_version_actual].nombre == ""){ //O(1)
        _textos_guardados[_version_actual] =_palabras; //O(P)
    } else{ //si tenia nombre: se descarta, y se le pone nombre (parametro)
        _versiones_con_nombre.erase(_versiones[_version_actual].nombre); //O(log(V))
        _nombres_versiones.erase(_versiones[_version_actual].nombre); // O(log(V))

    }
    _versiones[_version_actual].nombre = nombre; // O(1)
    _nombres_versiones.insert(nombre); //O(log(V))
    _versiones_con_nombre[nombre] = _version_actual; //O(log(V))

    //Complejidad: O(1)+O(P)+O(1)+O(log(V))+O(log(V)) si no tenia nombre previo, y O(log(V))+O(log(V))+O(1)+O(log(V))+O(log(V)) si ya tenia nombre previo   
    //Complejidad: O(P + log(V)) si no tenia nombre previo, y O(log(V)) si ya tenia nombre previo

}

int EditorVersionado::cargar_archivo(const string &archivo,
                                    const string &archivo_versiones) {
    /*
    
    Tengo dos archivos: uno con el texto y otro con el historial de versiones
    Tengo que reconstruir el texto y el historial de versiones a partir de estos archivos. borro lo viejo


    */

    ifstream arch_texto(archivo); // abro el archivo O(1)

    _palabras.clear(); //O(P)

    //Paso las palabras del archivo a _palabras
    string palabra; //O(1)
    while (arch_texto >> palabra) { //O(P)
        _palabras.push_back(palabra);//O(1) amortizado
    }

    arch_texto.close(); // cierro archivo, no lo necesito mas O(1)

    // limpio todo porque quiero cargar un nuevo documento
    _versiones.clear(); //O(V)
    _textos_guardados.clear(); //O(V*PMAX)
    _versiones_con_nombre.clear(); //O(V)
    _nombres_versiones.clear(); //O(V)


    ifstream arch_versiones(archivo_versiones); // abro el archivo de versiones O(1)

    // ahora voy a recuperar el nombre de la version 0
    string linea; //O(1)

    // leo la primera linea
    getline(arch_versiones, linea); //O(1)


    _versiones.push_back({0, true, "", linea}); //O(1) amortizado
    _textos_guardados.push_back({}); //O(1) amortizado

    // Si la versión 0 tiene nombre, lo registramos

    if (!linea.empty()) {//O(1)
        _versiones_con_nombre[linea] = 0; //O(log V)
        _nombres_versiones.insert(linea); //O(log V)
    }

    // reconstruyo el texto a medida que leemos las versiones
    vector<string> texto_version; //O(1)

    // Leemos las versiones restantes
    while (getline(arch_versiones, linea)) { //O(V)

        // para leer los datos dentro de linea por separado
        stringstream ss(linea); //O(1)

        int pos; //posicion donde se hizo la modificacion O(1)
        bool es_insercion; // si inserto o borro O(1)
        string palabra; // palabra insertada o borrada O(1)
        string nombre = ""; // nombre de la version, si tiene O(1)

        // leemos los primeros tres datos de la linea
        ss >> pos >> es_insercion >> palabra; //O(1)

        // por si tiene nombre, lo leemos
        ss >> nombre; //O(1)

        // agrego la versión a _versiones
        _versiones.push_back({pos, es_insercion, palabra, nombre}); //O(1) amortizado

        // Aplicamos la operación para reconstruir el texto de esta versión
        if (es_insercion) { //O(1)
            texto_version.insert(texto_version.begin() + pos, palabra); //O(PMAX)
        } else {
            texto_version.erase(texto_version.begin() + pos); //O(PMAX)
        }

        // Si la versión tiene nombre, guardamos una copia de su texto
        if (!nombre.empty()) { //O(1)
            int num_version = _versiones.size() - 1; //O(1)

            _versiones_con_nombre[nombre] = num_version; //O(log V)
            _nombres_versiones.insert(nombre); //O(log V)

            _textos_guardados.push_back(texto_version); //O(PMAX)
        } else {
            // Si no tiene nombre, guardamos un vector vacío
            _textos_guardados.push_back({}); //O(1) amortizado
        }
    }

    arch_versiones.close(); //O(1)

    
    _version_actual = _versiones.size() - 1; //O(1)

    
    return _versiones[_version_actual].pos; //O(1)

    //Complejidad: O(P)+O(1)+O(V)+O(V*PMAX)+O(log(V))+O(V*(PMAX+log(V)))+O(1)
    //Complejidad: O(P + V*PMAX + V*log(V))

}



void EditorVersionado::guardar_archivo(const string& archivo, const string& archivo_versiones) const
{
    /*
    Guardo el texto de la ultima version y el historial de modificaciones
    */

    
    vector<string> texto_final; //O(1)


    //recorro el historial, de la version 1 a la ultima, y voy reconstruyendo el texto final
    for (int i = 1; i < _versiones.size(); i++) { //O(V)
    
        if (_versiones[i].es_insercion) { //O(1)
            texto_final.insert(
                texto_final.begin() + _versiones[i].pos,
                _versiones[i].palabra
            ); //O(PMAX)
        } else {
            texto_final.erase(
                texto_final.begin() + _versiones[i].pos
            ); //O(PMAX)
        }
    }


    ofstream arch_texto(archivo); // abro el archivo O(1)

    // guardo todas las palabras del texto de la última versión
    for (int i = 0; i < texto_final.size(); i++) { //O(PMAX)
        arch_texto << texto_final[i]; //O(1)

        if (i < texto_final.size() - 1) { //O(1)
            arch_texto << " "; //O(1)
        }
    }

    arch_texto.close(); //O(1)

    // abro donde voy a guardar las versiones
    ofstream arch_versiones(archivo_versiones); //O(1)

    // me quedo con la version 0, es el nombre
    arch_versiones << _versiones[0].nombre << "\n"; //O(1)

    // guardo las demas versiones 
    for (int i = 1; i < _versiones.size(); i++) { //O(V)
        arch_versiones << _versiones[i].pos << " "
                        << _versiones[i].es_insercion << " "
                        << _versiones[i].palabra; //O(1)

        //si tiene nombre, lo guardo
        if (!_versiones[i].nombre.empty()) {//O(1)
            arch_versiones << " " << _versiones[i].nombre; //O(1)
        }

        arch_versiones << "\n"; //O(1)
    }

    arch_versiones.close();//O(1)

    //Complejidad:O(1)+O(V*PMAX)+O(PMAX)+O(1)+O(V)+O(1)
    //Complejidad: O(V*PMAX)
}