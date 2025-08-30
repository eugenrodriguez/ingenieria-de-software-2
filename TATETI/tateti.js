// Variables del juego
const tablero = Array(9).fill("");
let jugadorActual = 'X';
let juegoTerminado = false;
let historial = [];

// Elementos del DOM
const celdas = document.querySelectorAll('.celda');
const elementoEstado = document.getElementById('status');
const botonReiniciar = document.getElementById('reset');
const botonDeshacer = document.getElementById('undo');

// Líneas ganadoras (combinaciones de 3 en línea)
const LINEAS_GANADORAS = [
    [0, 1, 2], [3, 4, 5], [6, 7, 8], // horizontales
    [0, 3, 6], [1, 4, 7], [2, 5, 8], // verticales
    [0, 4, 8], [2, 4, 6]              // diagonales
];

// Función para renderizar el tablero
function renderizar() {
    celdas.forEach((celda, i) => {
        celda.textContent = tablero[i];
    });
}

// Función para actualizar el estado del juego
function actualizarEstado(texto, tipo = 'normal') {
    elementoEstado.textContent = texto;
    
    // Remover todas las clases de estado
    elementoEstado.classList.remove('ganador', 'empate');
    
    // Agregar la clase correspondiente
    if (tipo === 'ganador') {
        elementoEstado.classList.add('ganador');
    } else if (tipo === 'empate') {
        elementoEstado.classList.add('empate');
    }
}

// Función para verificar si hay un ganador
function obtenerGanador() {
    for (const [a, b, c] of LINEAS_GANADORAS) {
        if (tablero[a] && tablero[a] === tablero[b] && tablero[a] === tablero[c]) {
            return tablero[a];
        }
    }
    return null;
}

// Función para manejar el clic en una celda
function manejarClic(e) {
    const idx = Number(e.target.dataset.index);
    
    // Verificar si el juego terminó o la celda ya está ocupada
    if (juegoTerminado || tablero[idx]) return;
    
    // Hacer el movimiento
    tablero[idx] = jugadorActual;
    historial.push(idx);
    renderizar();
    
    // Verificar si hay un ganador
    const ganador = obtenerGanador();
    if (ganador) {
        juegoTerminado = true;
        actualizarEstado(`¡Ganó ${ganador}!`, 'ganador');
        return;
    }
    
    // Verificar si hay empate
    if (!tablero.includes("")) {
        juegoTerminado = true;
        actualizarEstado('¡Empate!', 'empate');
        return;
    }
    
    // Cambiar turno
    jugadorActual = jugadorActual === 'X' ? 'O' : 'X';
    actualizarEstado(`Turno de ${jugadorActual}`);
}

// Función para reiniciar el juego
function reiniciarJuego() {
    for (let i = 0; i < tablero.length; i++) tablero[i] = "";
    jugadorActual = 'X';
    juegoTerminado = false;
    historial.length = 0;
    renderizar();
    actualizarEstado('Turno de X');
}

// Función para deshacer el último movimiento
function deshacerMovimiento() {
    if (juegoTerminado || historial.length === 0) return;
    
    const ultimoIndice = historial.pop();
    tablero[ultimoIndice] = "";
    jugadorActual = jugadorActual === 'X' ? 'O' : 'X';
    renderizar();
    actualizarEstado(`Turno de ${jugadorActual}`);
}

// Event listeners
celdas.forEach(celda => celda.addEventListener('click', manejarClic));
botonReiniciar.addEventListener('click', reiniciarJuego);
botonDeshacer.addEventListener('click', deshacerMovimiento);

// Inicializar el juego
renderizar();