#ifndef FLIPLABEL_H
#define FLIPLABEL_H

#include <QLabel>
#include <QString>
#include <QMouseEvent>

class SecDialog; // Forward declaration (example 7)

class FlipLabel : public QLabel {
    Q_OBJECT
public:
    FlipLabel(SecDialog *parent);
    QPixmap frontPixmap, backPixmap;
    QString imagePath;  // added for example 7
    bool isFlipped = false;


    explicit FlipLabel(QWidget* parent = nullptr); // added (example 7)

    void setCardFaces(const QPixmap &front, const QPixmap &back, const QString &path);
    void toggleFlip();
    void easyFlip();
protected:
    void mousePressEvent(QMouseEvent* event) override;

private:

    SecDialog *secDialog;  // added example 7
};

#endif // FLIPLABEL_H
