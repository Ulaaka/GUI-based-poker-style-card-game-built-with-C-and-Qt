// THE CODE BELOW WAS MODIFIED FROM THE CANVAS FILE NAMED 'QTMEMORYGAME'

// FlipLabel.cpp

#include "FlipLabel.h"
#include "secdialog.h"
// Include to access MainWindow (example 7)

// The default constructor is commented out because we're using the constructor that accepts a MainWindow pointer.
// This version would be used if FlipLabel were constructed with a generic QWidget parent.
/*
FlipLabel::FlipLabel(QWidget* parent) : QLabel(parent) {
    setAlignment(Qt::AlignCenter);
}
*/

FlipLabel::FlipLabel(QWidget* parent)
    : QLabel(parent), secDialog(qobject_cast<SecDialog*>(parent)) {
    setAlignment(Qt::AlignCenter);
    // used this becasue sometimes buttons needed to be double clicked to work
    setAttribute(Qt::WA_TransparentForMouseEvents, false);
}

// Constructor for FlipLabel that accepts a MainWindow pointer as its parent.
// The MainWindow pointer is cast to a QWidget pointer to initialize the QLabel base class.
FlipLabel::FlipLabel(SecDialog *parent)
    : QLabel(static_cast<QWidget *>(parent)), secDialog(parent) {
    setAlignment(Qt::AlignCenter);  // Center-align the label's content
    // used this becasue sometimes buttons needed to be double clicked to work
    setAttribute(Qt::WA_TransparentForMouseEvents, false);
}

// Sets up the card images and the corresponding image path.
// Parameters:
//   - front: The image displayed when the card is face-up.
//   - back: The image displayed when the card is face-down.
//   - path: The file path associated with the front image (used for matching).
void FlipLabel::setCardFaces(const QPixmap &front, const QPixmap &back,
                             const QString &path) {
    frontPixmap = front;         // Store the front image
    backPixmap = back;           // Store the back image
    imagePath = path;            // Set the image path for matching purposes
    setPixmap(backPixmap);       // Display the back image initially (card starts face-down)
}

// Handles mouse press events on the card.
// It flips the card only if it is not already flipped and if additional flips are allowed.
void FlipLabel::mousePressEvent(QMouseEvent *event) {
    Q_UNUSED(event);  // Prevent unused parameter warnings
    toggleFlip();                    // Flip the card (change its state)
}

// Toggles the card's state between face-up and face-down.
// If the card is face-up, it sets the back image and marks it as unflipped.
// If the card is face-down, it sets the front image and marks it as flipped.
void FlipLabel::toggleFlip() {
    if (isFlipped) {
        setPixmap(backPixmap);  // Show the back image if currently flipped
        isFlipped = false;      // Update state: card is now face-down
    } else {
        setPixmap(frontPixmap); // Show the front image if currently face-down
        isFlipped = true;       // Update state: card is now face-up
    }
}

void FlipLabel::easyFlip(){
    isFlipped = false;
}
