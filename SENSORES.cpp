#include <QObject>
#include <QDebug>

// 1. Emisor (Sensor)
class SensorTemperatura : public QObject {
    Q_OBJECT
public:
    explicit SensorTemperatura(QObject *parent = nullptr) : QObject(parent) {}

    void leer(double temp) {
        if (temp > 30.0) {
            emit alertaCalor(temp); // Dispara el evento de alto nivel
        }
    }

signals:
    void alertaCalor(double temperatura); // Sin implementación (la genera MOC)
};

// 2. Receptor (Sistema de Enfriamiento)
class Ventilador : public QObject {
    Q_OBJECT
public slots:
    void encender(double temp) {
        qDebug() << "Activando ventilador. Temperatura detectada:" << temp;
    }
};

// 3. Conexión en el flujo principal
int main() {
    SensorTemperatura sensor;
    Ventilador ventilador;

    // Conexión con seguridad de tipos (Type-Safe) en tiempo de compilación
    QObject::connect(&sensor, &SensorTemperatura::alertaCalor,
                     &ventilador, &Ventilador::encender);

    sensor.leer(32.5); // Dispara la cadena de ejecución
    return 0;
}