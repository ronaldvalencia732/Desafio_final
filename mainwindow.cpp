#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>
#include <QFont>
#include <QUrl>
#include <QMessageBox>
#include <cmath>
#include <exception>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    ultimaDirX = 1.0f;
    ultimaDirY = 0.0f;
    juegoPausado = false;
    jugadorControlado = nullptr;
    dificultadActual = 2;

    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 800, 600);

    view = new QGraphicsView(scene, this);
    view->setGeometry(0, 0, 800, 600);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setFocus();
    setFixedSize(800, 600);

    try {
        inicializarAudio();

        gestorNivel = new nivel(this);
        pelota = new balon();
        scene->addItem(pelota);

        textoFase = new QGraphicsTextItem();
        textoFase->setFont(QFont("Arial", 10, QFont::Bold));
        textoFase->setDefaultTextColor(Qt::yellow);
        textoFase->setPos(15, 6);
        scene->addItem(textoFase);

        textoMarcador = new QGraphicsTextItem();
        textoMarcador->setFont(QFont("Arial", 12, QFont::Bold));
        textoMarcador->setDefaultTextColor(Qt::white);
        textoMarcador->setPos(300, 5);
        scene->addItem(textoMarcador);

        textoDificultad = new QGraphicsTextItem();
        textoDificultad->setFont(QFont("Arial", 10, QFont::Bold));
        textoDificultad->setDefaultTextColor(QColor(150, 255, 150));
        textoDificultad->setPos(505, 6);
        scene->addItem(textoDificultad);

        textoTiempo = new QGraphicsTextItem();
        textoTiempo->setFont(QFont("Arial", 12, QFont::Bold));
        textoTiempo->setDefaultTextColor(Qt::cyan);
        textoTiempo->setPos(675, 5);
        scene->addItem(textoTiempo);

        textoMensajeCentral = new QGraphicsTextItem();
        textoMensajeCentral->setFont(QFont("Arial", 16, QFont::Bold));
        textoMensajeCentral->setZValue(10);
        scene->addItem(textoMensajeCentral);

        timerJuego = new QTimer(this);
        connect(timerJuego, &QTimer::timeout, this, &MainWindow::cicloDeJuego);
        timerJuego->start(20);

        timerReloj = new QTimer(this);
        connect(timerReloj, &QTimer::timeout, this, &MainWindow::actualizarReloj);
        timerReloj->start(1000);

        iniciarNivel(1);
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error de Inicializacion", e.what());
    }
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::inicializarAudio() {
    sonidoCancha = new QSoundEffect(this);
    sonidoCancha->setSource(QUrl("qrc:/sonidos/ambiente_cancha.wav"));
    sonidoCancha->setLoopCount(QSoundEffect::Infinite);
    sonidoCancha->setVolume(0.35f);

    sonidoLluvia = new QSoundEffect(this);
    sonidoLluvia->setSource(QUrl("qrc:/sonidos/ambiente.wav"));
    sonidoLluvia->setLoopCount(QSoundEffect::Infinite);
    sonidoLluvia->setVolume(0.40f);

    sonidoPatear = new QSoundEffect(this);
    sonidoPatear->setSource(QUrl("qrc:/sonidos/patear.wav"));
    sonidoPatear->setVolume(0.75f);

    sonidoGol = new QSoundEffect(this);
    sonidoGol->setSource(QUrl("qrc:/sonidos/gol.wav"));
    sonidoGol->setVolume(0.85f);
}

void MainWindow::actualizarAmbienteSonoro(int numeroNivel) {
    if (numeroNivel == 1 || numeroNivel == 2) {
        if (sonidoLluvia->isPlaying()) {
            sonidoLluvia->stop();
        }
        if (sonidoCancha->status() != QSoundEffect::Error && !sonidoCancha->isPlaying()) {
            sonidoCancha->play();
        }
    } else if (numeroNivel == 3) {
        if (sonidoCancha->isPlaying()) {
            sonidoCancha->stop();
        }
        if (sonidoLluvia->status() != QSoundEffect::Error && !sonidoLluvia->isPlaying()) {
            sonidoLluvia->play();
        }
    }
}

void MainWindow::mostrarMensajeCentrado(const QString &mensaje, const QColor &color) {
    textoMensajeCentral->setDefaultTextColor(color);
    textoMensajeCentral->setPlainText(mensaje);

    qreal anchoTexto = textoMensajeCentral->boundingRect().width();
    qreal altoTexto = textoMensajeCentral->boundingRect().height();
    textoMensajeCentral->setPos((800.0 - anchoTexto) / 2.0, (600.0 - altoTexto) / 2.0);
}

void MainWindow::aplicarDificultadTactica(int nivelDificultad) {
    dificultadActual = nivelDificultad;

    float visionAgente = 380.0f;
    float reaccionAgente = 1.2f;
    float vientoExtra = 0.0f;

    if (dificultadActual == 1) {
        visionAgente = 220.0f;
        reaccionAgente = 0.85f;
        vientoExtra = 0.0f;
    } else if (dificultadActual == 2) {
        visionAgente = 380.0f;
        reaccionAgente = 1.2f;
        vientoExtra = 0.25f;
    } else {
        visionAgente = 540.0f;
        reaccionAgente = 1.65f;
        vientoExtra = 0.42f;
    }

    for (rival *r : listaRivales) {
        r->configurarTacticaAgente(visionAgente, reaccionAgente);
    }

    if (gestorNivel->getNumeroNivel() == 3) {
        pelota->configurarViento(dificultadActual > 1, vientoExtra);
    } else {
        pelota->configurarViento(false, 0.0f);
    }

    actualizarHUD();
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

    if (numeroNivel == 3) {
        // Coordenadas dentro del césped del estadio (Nivel 3)
        jugador *macnelly = new jugador("Macnelly", 260, 325);
        macnelly->setLimitesCancha(85.0f, 675.0f, 200.0f, 445.0f);
        equipoNacional << macnelly;
        scene->addItem(macnelly);
        cambiarJugadorControlado(macnelly);
    } else {
        // Coordenadas para cancha completa (Niveles 1 y 2)
        jugador *macnelly = new jugador("Macnelly", 250, 280);
        macnelly->setLimitesCancha(35.0f, 715.0f, 20.0f, 525.0f);
        equipoNacional << macnelly;

        if (numeroNivel == 1) {
            jugador *berrio = new jugador("Berrio", 430, 140);
            berrio->setLimitesCancha(35.0f, 715.0f, 20.0f, 525.0f);
            jugador *borja = new jugador("Borja", 440, 420);
            borja->setLimitesCancha(35.0f, 715.0f, 20.0f, 525.0f);
            equipoNacional << berrio << borja;
        } else if (numeroNivel == 2) {
            jugador *borja = new jugador("Borja", 430, 170);
            borja->setLimitesCancha(35.0f, 715.0f, 20.0f, 525.0f);
            equipoNacional << borja;
        }

        for (jugador *j : equipoNacional) {
            scene->addItem(j);
        }
        cambiarJugadorControlado(macnelly);
    }
}

void MainWindow::iniciarNivel(int numero) {
    try {
        gestorNivel->cargarNivel(numero);
        actualizarAmbienteSonoro(numero);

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

        configurarEquipoNacional(numero);
        limpiarRivales();
        float mult = gestorNivel->getMultiplicadorVelocidad();

        if (numero == 3) {
            // Configuración espacial exacta del césped del Nivel 3
            pelota->configurarLimitesCampo(105.0f, 685.0f, 225.0f, 475.0f, 290.0f, 385.0f);
            pelota->reiniciarPosicion(395, 345);

            rival *arquero = new rival("Arquero", 650, 320, 285, 360);
            arquero->setMultiplicadorVelocidad(mult);
            listaRivales << arquero;

            rival *d1 = new rival("Defensor", 495, 250, 210, 340);
            d1->setMultiplicadorVelocidad(mult);
            listaRivales << d1;

            rival *d2 = new rival("Defensor", 560, 390, 315, 435);
            d2->setMultiplicadorVelocidad(mult);
            listaRivales << d2;
        } else {
            // Configuración espacial de los Niveles 1 y 2
            pelota->configurarLimitesCampo(42.0f, 742.0f, 35.0f, 550.0f, 235.0f, 365.0f);
            pelota->reiniciarPosicion(400, 300);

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
        }

        for (rival *r : listaRivales) {
            scene->addItem(r);
        }

        aplicarDificultadTactica(dificultadActual);
    } catch (const std::exception &e) {
        QMessageBox::warning(this, "Error cargando nivel", e.what());
    }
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

    QString nomDif = (dificultadActual == 1) ? "F1:AMATEUR" :
                         (dificultadActual == 2) ? "F2:PRO" : "F3:LEYENDA";
    textoDificultad->setPlainText(nomDif);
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

    if (teclasPresionadas.contains(Qt::Key_W) || teclasPresionadas.contains(Qt::Key_Up)) dy -= 1.0f;
    if (teclasPresionadas.contains(Qt::Key_S) || teclasPresionadas.contains(Qt::Key_Down)) dy += 1.0f;
    if (teclasPresionadas.contains(Qt::Key_A) || teclasPresionadas.contains(Qt::Key_Left)) dx -= 1.0f;
    if (teclasPresionadas.contains(Qt::Key_D) || teclasPresionadas.contains(Qt::Key_Right)) dx += 1.0f;

    if (dx != 0.0f || dy != 0.0f) {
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

    procesarMovimientoJugador();

    for (jugador *j : equipoNacional) {
        if (j != jugadorControlado) {
            j->actualizar();

            if (j->collidesWithItem(pelota) && pelota->getPosZ() < 15.0f) {
                cambiarJugadorControlado(j);
                pelota->patear(ultimaDirX * 2.0f, ultimaDirY * 2.0f, 0.0f);
            }
        }
    }

    float bx = pelota->getPosX();
    float by = pelota->getPosY();
    float bz = pelota->getPosZ();
    float bvx = pelota->getVelX();
    float bvy = pelota->getVelY();

    for (rival *r : listaRivales) {
        r->cicloAgente(bx, by, bvx, bvy);
    }

    bool esFinal = (gestorNivel->getNumeroNivel() == 3);
    float golDerX = esFinal ? 682.0f : 740.0f;
    float golIzqX = esFinal ? 105.0f : 42.0f;
    float golYMin = esFinal ? 290.0f : 235.0f;
    float golYMax = esFinal ? 385.0f : 365.0f;
    float centroX = esFinal ? 395.0f : 400.0f;
    float centroY = esFinal ? 345.0f : 300.0f;

    // 1. Verificar GOL a favor en arco derecho
    if (bx >= golDerX && by >= golYMin && by <= golYMax) {
        if (sonidoGol->status() != QSoundEffect::Error) {
            sonidoGol->play();
        }

        golesNacional++;
        actualizarHUD();

        for (rival *r : listaRivales) {
            r->aprender(by);
        }

        if (golesNacional >= gestorNivel->getGolesObjetivo()) {
            if (gestorNivel->getNumeroNivel() < 3) {
                iniciarNivel(gestorNivel->getNumeroNivel() + 1);
            } else {
                juegoPausado = true;
                mostrarMensajeCentrado("¡CAMPEÓN DE LA LIBERTADORES! - PRESIONA 'R' PARA REINTENTAR", QColor(50, 255, 100));
            }
            return;
        }

        pelota->reiniciarPosicion(centroX, centroY);
        return;
    }

    // 2. Verificar GOL en contra en arco izquierdo
    if (bx <= golIzqX && by >= golYMin && by <= golYMax) {
        golesRival++;
        actualizarHUD();
        pelota->reiniciarPosicion(centroX, centroY);
        return;
    }

    // 3. Intercepción de los rivales
    float limiteArqueroX = esFinal ? 635.0f : 690.0f;
    for (rival *r : listaRivales) {
        if (pelota->collidesWithItem(r)) {
            bool esArquero = (r->getPosX() > limiteArqueroX);
            if (esArquero || bz < 14.0f) {
                if (sonidoPatear->status() != QSoundEffect::Error) {
                    sonidoPatear->play();
                }
                float despejeY = (by < r->y() + 20) ? -4.5f : 4.5f;
                pelota->patear(-9.5f, despejeY, 3.0f);
                break;
            }
        }
    }
}

void MainWindow::verificarContactoBalon() {
    if (jugadorControlado != nullptr && jugadorControlado->collidesWithItem(pelota) && pelota->getPosZ() < 12.0f) {
        pelota->patear(ultimaDirX * 4.2f, ultimaDirY * 4.2f, 0.0f);
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) return;

    if (event->key() == Qt::Key_F1) {
        aplicarDificultadTactica(1);
        return;
    } else if (event->key() == Qt::Key_F2) {
        aplicarDificultadTactica(2);
        return;
    } else if (event->key() == Qt::Key_F3) {
        aplicarDificultadTactica(3);
        return;
    }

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

    if (event->key() == Qt::Key_F) {
        if (distancia < 65.0f) {
            if (sonidoPatear->status() != QSoundEffect::Error) sonidoPatear->play();
            pelota->patear(ultimaDirX * 11.5f, ultimaDirY * 11.5f, 0.0f);
        }
    }
    else if (event->key() == Qt::Key_Space) {
        if (distancia < 65.0f) {
            if (sonidoPatear->status() != QSoundEffect::Error) sonidoPatear->play();
            pelota->patear(ultimaDirX * 14.5f, ultimaDirY * 14.5f, 6.2f);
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