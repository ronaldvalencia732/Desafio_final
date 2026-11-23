#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QFont>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ultimaDirX = 1.0f;
    ultimaDirY = 0.0f;
    juegoPausado = false;
    jugadorControlado = nullptr;

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 800, 600);

    view = new QGraphicsView(scene, this);
    view->setGeometry(0, 0, 800, 600);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setFocus();
    setFixedSize(800, 600);

    // Instanciar gestor de niveles y balón
    gestorNivel = new nivel(this);
    pelota = new balon();
    scene->addItem(pelota);

    // Configurar textos del HUD
    textoFase = new QGraphicsTextItem();
    textoFase->setFont(QFont("Arial", 11, QFont::Bold));
    textoFase->setDefaultTextColor(Qt::yellow);
    textoFase->setPos(20, 6);
    scene->addItem(textoFase);

    textoMarcador = new QGraphicsTextItem();
    textoMarcador->setFont(QFont("Arial", 13, QFont::Bold));
    textoMarcador->setDefaultTextColor(Qt::white);
    textoMarcador->setPos(320, 5);
    scene->addItem(textoMarcador);

    textoTiempo = new QGraphicsTextItem();
    textoTiempo->setFont(QFont("Arial", 13, QFont::Bold));
    textoTiempo->setDefaultTextColor(Qt::cyan);
    textoTiempo->setPos(650, 5);
    scene->addItem(textoTiempo);

    textoMensajeCentral = new QGraphicsTextItem();
    textoMensajeCentral->setFont(QFont("Arial", 16, QFont::Bold));
    textoMensajeCentral->setZValue(10);
    scene->addItem(textoMensajeCentral);

    // Timers de física/movimiento (50 FPS) y reloj de partido
    timerJuego = new QTimer(this);
    connect(timerJuego, &QTimer::timeout, this, &MainWindow::cicloDeJuego);
    timerJuego->start(20);

    timerReloj = new QTimer(this);
    connect(timerReloj, &QTimer::timeout, this, &MainWindow::actualizarReloj);
    timerReloj->start(1000);

    iniciarNivel(1);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::mostrarMensajeCentrado(const QString &mensaje, const QColor &color) {
    textoMensajeCentral->setDefaultTextColor(color);
    textoMensajeCentral->setPlainText(mensaje);

    qreal anchoTexto = textoMensajeCentral->boundingRect().width();
    qreal altoTexto = textoMensajeCentral->boundingRect().height();
    textoMensajeCentral->setPos((800.0 - anchoTexto) / 2.0, (600.0 - altoTexto) / 2.0);
}

void MainWindow::limpiarRivales() {
    for (rival *r : listaRivales) {
        scene->removeItem(r);
        delete r;
    }
    listaRivales.clear();
}

void MainWindow::limpiarEquipo() {
    for (jugador *j : equipoNacional) {
        scene->removeItem(j);
        delete j;
    }
    equipoNacional.clear();
    jugadorControlado = nullptr;
}

void MainWindow::cambiarJugadorControlado(jugador *nuevoJugador) {
    if (nuevoJugador == nullptr || nuevoJugador == jugadorControlado) return;

    for (jugador *j : equipoNacional) {
        j->setControlado(j == nuevoJugador);
    }
    jugadorControlado = nuevoJugador;
}

void MainWindow::configurarEquipoNacional(int numeroNivel) {
    limpiarEquipo();

    // En el Nivel 1 tenemos 3 jugadores verdolagas disponibles para jugar y hacer pases
    jugador *macnelly = new jugador("Macnelly", 250, 280);
    equipoNacional << macnelly;

    if (numeroNivel == 1) {
        jugador *berrio = new jugador("Berrio", 430, 140);
        jugador *borja = new jugador("Borja", 440, 420);
        equipoNacional << berrio << borja;
    } else if (numeroNivel == 2) {
        jugador *borja = new jugador("Borja", 430, 170);
        equipoNacional << borja;
    }

    for (jugador *j : equipoNacional) {
        scene->addItem(j);
    }

    cambiarJugadorControlado(macnelly);
}

void MainWindow::iniciarNivel(int numero) {
    gestorNivel->cargarNivel(numero);

    golesNacional = 0;
    golesRival = 0;
    segundosRestantes = gestorNivel->getTiempoLimite();
    juegoPausado = false;
    teclasPresionadas.clear();
    textoMensajeCentral->setPlainText("");

    QPixmap fondo(gestorNivel->getRutaFondo());
    if (!fondo.isNull()) {
        scene->setBackgroundBrush(fondo.scaled(800, 600, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
    }

    pelota->reiniciarPosicion(400, 300);
    configurarEquipoNacional(numero);

    limpiarRivales();
    float mult = gestorNivel->getMultiplicadorVelocidad();

    rival *arquero = new rival("Arquero", 715, 275, 220, 330);
    arquero->setMultiplicadorVelocidad(mult);
    listaRivales << arquero;

    int defs = gestorNivel->getCantidadDefensores();
    if (defs >= 1) {
        rival *d1 = new rival("Defensor", 520, 180, 90, 320);
        d1->setMultiplicadorVelocidad(mult);
        listaRivales << d1;
    }
    if (defs >= 2) {
        rival *d2 = new rival("Defensor", 600, 380, 250, 500);
        d2->setMultiplicadorVelocidad(mult);
        listaRivales << d2;
    }
    if (defs >= 3) {
        rival *d3 = new rival("Defensor", 450, 280, 120, 460);
        d3->setMultiplicadorVelocidad(mult);
        listaRivales << d3;
    }

    for (rival *r : listaRivales) {
        scene->addItem(r);
    }

    actualizarHUD();
}

void MainWindow::actualizarHUD() {
    textoFase->setPlainText(gestorNivel->getNombreFase());
    textoMarcador->setPlainText(
        QString("NAL %1/%2 - %3 %4")
            .arg(golesNacional)
            .arg(gestorNivel->getGolesObjetivo())
            .arg(golesRival)
            .arg(gestorNivel->getRivalNombre())
        );
    textoTiempo->setPlainText(QString("TIEMPO: %1s").arg(segundosRestantes));
}

void MainWindow::actualizarReloj() {
    if (juegoPausado) return;

    segundosRestantes--;
    actualizarHUD();

    if (segundosRestantes <= 0) {
        juegoPausado = true;
        mostrarMensajeCentrado("TIEMPO AGOTADO - PRESIONA 'R' PARA REINTENTAR", Qt::white);
    }
}

void MainWindow::procesarMovimientoJugador() {
    if (jugadorControlado == nullptr) return;

    float dx = 0.0f;
    float dy = 0.0f;

    if (teclasPresionadas.contains(Qt::Key_W) || teclasPresionadas.contains(Qt::Key_Up)) {
        dy -= 1.0f;
    }
    if (teclasPresionadas.contains(Qt::Key_S) || teclasPresionadas.contains(Qt::Key_Down)) {
        dy += 1.0f;
    }
    if (teclasPresionadas.contains(Qt::Key_A) || teclasPresionadas.contains(Qt::Key_Left)) {
        dx -= 1.0f;
    }
    if (teclasPresionadas.contains(Qt::Key_D) || teclasPresionadas.contains(Qt::Key_Right)) {
        dx += 1.0f;
    }

    if (dx != 0.0f || dy != 0.0f) {
        // Normalizar dirección para que los pases y disparos en diagonal sean exactos
        float mag = std::sqrt(dx * dx + dy * dy);
        ultimaDirX = dx / mag;
        ultimaDirY = dy / mag;

        jugadorControlado->mover(dx, dy);
        verificarContactoBalon();
    } else {
        jugadorControlado->mover(0, 0);
    }
}

void MainWindow::cicloDeJuego() {
    if (juegoPausado) return;

    // 1. Mover al jugador controlado (soporta diagonales como W+D)
    procesarMovimientoJugador();

    // 2. Mover suavemente a los compañeros que no tienen el control y detectar recepción de pase
    for (jugador *j : equipoNacional) {
        if (j != jugadorControlado) {
            j->moverAutonomo();

            // Si el balón toca a un compañero, este recibe el pase y toma el control
            if (j->collidesWithItem(pelota)) {
                cambiarJugadorControlado(j);
                pelota->patear(ultimaDirX * 2.0f, ultimaDirY * 2.0f); // Controla el balón suavemente
            }
        }
    }

    float bx = pelota->getPosX();
    float by = pelota->getPosY();

    // 3. Verificar GOL a favor en arco derecho
    if (bx >= 740 && by >= 235 && by <= 365) {
        golesNacional++;
        actualizarHUD();

        if (golesNacional >= gestorNivel->getGolesObjetivo()) {
            if (gestorNivel->getNumeroNivel() < 3) {
                iniciarNivel(gestorNivel->getNumeroNivel() + 1);
            } else {
                juegoPausado = true;
                mostrarMensajeCentrado("¡CAMPEÓN DE LA LIBERTADORES! - PRESIONA 'R' PARA REINTENTAR", QColor(50, 255, 100));
            }
            return;
        }

        pelota->reiniciarPosicion(400, 300);
        return;
    }

    // 4. Verificar GOL en contra en arco izquierdo
    if (bx <= 42 && by >= 235 && by <= 365) {
        golesRival++;
        actualizarHUD();
        pelota->reiniciarPosicion(400, 300);
        return;
    }

    // 5. Intercepción / despeje de los rivales
    for (rival *r : listaRivales) {
        if (pelota->collidesWithItem(r)) {
            float despejeY = (by < r->y() + 20) ? -4.5f : 4.5f;
            pelota->patear(-9.5f, despejeY);
            break;
        }
    }
}

void MainWindow::verificarContactoBalon() {
    if (jugadorControlado != nullptr && jugadorControlado->collidesWithItem(pelota)) {
        pelota->patear(ultimaDirX * 4.2f, ultimaDirY * 4.2f);
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) return;

    if (event->key() == Qt::Key_R) {
        if (gestorNivel->getNumeroNivel() == 3 && golesNacional >= gestorNivel->getGolesObjetivo()) {
            iniciarNivel(1);
        } else {
            iniciarNivel(gestorNivel->getNumeroNivel());
        }
        return;
    }

    teclasPresionadas.insert(event->key());

    if (juegoPausado || jugadorControlado == nullptr || pelota == nullptr) return;

    float dx = pelota->x() - (jugadorControlado->x() + 20);
    float dy = pelota->y() - (jugadorControlado->y() + 25);
    float distancia = std::sqrt(dx * dx + dy * dy);

    // Tecla F: Pase rápido en la dirección actual (incluyendo diagonales)
    if (event->key() == Qt::Key_F) {
        if (distancia < 65.0f) {
            pelota->patear(ultimaDirX * 11.5f, ultimaDirY * 11.5f);
        }
    }
    // Barra Espaciadora: Remate potente al arco
    else if (event->key() == Qt::Key_Space) {
        if (distancia < 65.0f) {
            pelota->patear(ultimaDirX * 15.5f, ultimaDirY * 15.5f);
        }
    }
    else if (event->key() == Qt::Key_1) {
        jugadorControlado->activarHabilidadEspecial("Veloz");
    }
    else if (event->key() == Qt::Key_2) {
        jugadorControlado->activarHabilidadEspecial("Arriesgado");
    }
}

void MainWindow::keyReleaseEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) return;
    teclasPresionadas.remove(event->key());
}