#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsTextItem>
#include <QKeyEvent>
#include <QTimer>
#include <QList>
#include <QSet>
#include <QColor>
#include <QSoundEffect>
#include "jugador.h"
#include "balon.h"
#include "rival.h"
#include "nivel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void cicloDeJuego();
    void actualizarReloj();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    QGraphicsView *view;

    nivel *gestorNivel;
    QList<jugador*> equipoNacional;
    jugador *jugadorControlado;
    balon *pelota;
    QList<rival*> listaRivales;

    QSet<int> teclasPresionadas;

    QGraphicsTextItem *textoFase;
    QGraphicsTextItem *textoMarcador;
    QGraphicsTextItem *textoTiempo;
    QGraphicsTextItem *textoDificultad;
    QGraphicsTextItem *textoMensajeCentral;

    // Sistema de Audio: 2 ambientes por nivel + 2 efectos de evento
    QSoundEffect *sonidoCancha;
    QSoundEffect *sonidoLluvia;
    QSoundEffect *sonidoPatear;
    QSoundEffect *sonidoGol;

    QTimer *timerJuego;
    QTimer *timerReloj;

    int golesNacional;
    int golesRival;
    int segundosRestantes;
    int dificultadActual; // 1 = Amateur, 2 = Profesional, 3 = Leyenda
    bool juegoPausado;

    float ultimaDirX;
    float ultimaDirY;

    void inicializarAudio();
    void actualizarAmbienteSonoro(int numeroNivel);
    void iniciarNivel(int numero);
    void aplicarDificultadTactica(int nivelDificultad);
    void configurarEquipoNacional(int numeroNivel);
    void cambiarJugadorControlado(jugador *nuevoJugador);
    void limpiarRivales();
    void limpiarEquipo();
    void verificarContactoBalon();
    void procesarMovimientoJugador();
    void actualizarHUD();
    void mostrarMensajeCentrado(const QString &mensaje, const QColor &color);
};

#endif // MAINWINDOW_H