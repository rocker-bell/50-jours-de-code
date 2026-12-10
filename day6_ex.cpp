// Contrôle C++ – Gestion dynamique des tableaux, piles et files
//  ### Exercice unique
// Avec correction
// Durée : 1h30
// Niveau : intermédiaire
// Partie 1 – Énoncé
// On souhaite développer une application C++ permettant de gérer les notes des étudiants à l'aide d'un tableau dynamique, d'une pile et d'une file.

// Le programme doit réaliser les opérations suivantes.

// Question 1 – Saisie et allocation mémoire (4 points)
// Demander à l'utilisateur de saisir le nombre d'étudiants n.

// Déclarer un pointeur int *T.

// Utiliser malloc() pour réserver la mémoire nécessaire à n entiers.

// Saisir les notes avec cin et une boucle for.

// Afficher les notes avec cout.

// Question 2 – calloc et realloc (4 points)
// Déclarer un deuxième pointeur int *A.

// Utiliser calloc() pour créer un tableau de n entiers initialisés à zéro.

// Afficher les valeurs de ce tableau.

// Utiliser realloc() pour augmenter la taille du tableau T de deux cases.

// Saisir deux nouvelles notes.

// Afficher le tableau après son agrandissement.

// Question 3 – Gestion de la pile (3 points)
// Créer une pile contenant les notes des étudiants.

// Implémenter les fonctions :

// push() : ajouter une note.

// pop() : supprimer la dernière note.

// displayStack() : afficher les éléments de la pile.

// sizeStack() : retourner le nombre d'éléments.

// Question 4 – Gestion de la file (3 points)
// Créer une file contenant les mêmes notes.

// Implémenter :

// enqueue() : ajouter une note.

// dequeue() : supprimer le premier élément.

// displayQueue() : afficher la file.

// sizeQueue() : retourner le nombre d'éléments.

// Question 5 – Pointeurs et chaînes (2 points)
// Déclarer un pointeur int *p.

// Utiliser & pour récupérer l'adresse d'une variable.

// Utiliser *p pour afficher ou modifier sa valeur.

// Déclarer une chaîne string message.

// Afficher sa longueur avec length().

// Question 6 – Complexité temporelle (4 points)
// Donner la complexité des opérations suivantes :

// Une boucle for simple.

// Deux boucles for imbriquées.

// Une boucle while qui multiplie i par 2.

// L'accès à T[i].

// push() et pop().

// enqueue() et dequeue().

// L'affichage de tous les éléments d'un tableau.

// realloc() dans le pire cas.



#include <iostream>
#include <cstdlib>
#include <string>
using namespace std;

// ===============================
// STRUCTURE DE LA PILE
// ===============================

struct Stack {
    int T[100];
    int top = -1;
};

// ===============================
// STRUCTURE DE LA FILE
// ===============================

struct Queue {
    int T[100];
    int front = 0;
    int rear = -1;
};

// ===============================
// OPERATIONS PILE
// ===============================

void push(Stack &s, int x) {

    if (s.top == 99) {
        cout << "Pile pleine !" << endl;
    }
    else {
        s.T[++s.top] = x;
    }
}

void pop(Stack &s) {

    if (s.top == -1) {
        cout << "Pile vide !" << endl;
    }
    else {
        cout << "Element supprime : "
             << s.T[s.top] << endl;

        s.top--;
    }
}

void displayStack(Stack s) {

    cout << "Pile : ";

    for (int i = s.top; i >= 0; i--) {
        cout << s.T[i] << " ";
    }

    cout << endl;
}

int sizeStack(Stack s) {
    return s.top + 1;
}

// ===============================
// OPERATIONS FILE
// ===============================

void enqueue(Queue &q, int x) {

    if (q.rear == 99) {
        cout << "File pleine !" << endl;
    }
    else {
        q.T[++q.rear] = x;
    }
}

void dequeue(Queue &q) {

    if (q.front > q.rear) {
        cout << "File vide !" << endl;
    }
    else {
        cout << "Element supprime : "
             << q.T[q.front] << endl;

        q.front++;
    }
}

void displayQueue(Queue q) {

    cout << "File : ";

    for (int i = q.front; i <= q.rear; i++) {
        cout << q.T[i] << " ";
    }

    cout << endl;
}

int sizeQueue(Queue q) {
    return q.rear - q.front + 1;
}

// ===============================
// PROGRAMME PRINCIPAL
// ===============================

int main() {

    int n;

    cout << "Nombre d'etudiants : ";
    cin >> n;

    if (n < 1 || n > 98) {
        cout << "Nombre invalide !" << endl;
        return 1;
    }

    // 1. MALLOC

    int *T = (int*)malloc(n * sizeof(int));

    if (T == NULL) {
        cout << "Erreur malloc !" << endl;
        return 1;
    }

    cout << "\n--- SAISIE DES NOTES ---\n";

    for (int i = 0; i < n; i++) {

        cout << "Note " << i + 1 << " : ";
        cin >> T[i];
    }

    cout << "\nNotes initiales : ";

    for (int i = 0; i < n; i++) {
        cout << T[i] << " ";
    }

    // 2. CALLOC

    int *A = (int*)calloc(n, sizeof(int));

    if (A == NULL) {
        free(T);
        cout << "Erreur calloc !" << endl;
        return 1;
    }

    cout << "\n\n--- CALLOC ---\n";

    for (int i = 0; i < n; i++) {
        cout << A[i] << " ";
    }

    // 3. REALLOC

    int *temp = (int*)realloc(
        T, (n + 2) * sizeof(int)
    );

    if (temp == NULL) {
        free(T);
        free(A);
        cout << "\nErreur realloc !" << endl;
        return 1;
    }

    T = temp;

    cout << "\n\n--- AJOUT DE DEUX NOTES ---\n";

    for (int i = n; i < n + 2; i++) {

        cout << "Nouvelle note : ";
        cin >> T[i];
    }

    n = n + 2;

    cout << "\nTableau final : ";

    for (int i = 0; i < n; i++) {
        cout << T[i] << " ";
    }

    // 4. PILE

    Stack s;

    for (int i = 0; i < n; i++) {
        push(s, T[i]);
    }

    cout << "\n\n--- PILE ---\n";

    displayStack(s);

    cout << "Taille pile : "
         << sizeStack(s) << endl;

    pop(s);

    displayStack(s);

    // 5. FILE

    Queue q;

    for (int i = 0; i < n; i++) {
        enqueue(q, T[i]);
    }

    cout << "\n--- FILE ---\n";

    displayQueue(q);

    cout << "Taille file : "
         << sizeQueue(q) << endl;

    dequeue(q);

    displayQueue(q);

    // 6. POINTEURS

    cout << "\n--- POINTEURS ---\n";

    int x = 100;

    int *p = &x;

    cout << "Adresse de x : " << &x << endl;

    cout << "Adresse stockee dans p : "
         << p << endl;

    cout << "Valeur de x : " << x << endl;

    cout << "Valeur pointee : " << *p << endl;

    *p = 200;

    cout << "Nouvelle valeur de x : "
         << x << endl;

    // 7. STRING LENGTH

    cout << "\n--- STRING ---\n";

    string message = "Bonjour C++";

    cout << "Message : " << message << endl;

    cout << "Longueur : "
         << message.length() << endl;

    // 8. SIZE

    cout << "\n--- TAILLES ---\n";

    cout << "Nombre de notes : " << n << endl;

    cout << "Taille pile : "
         << sizeStack(s) << endl;

    cout << "Taille file : "
         << sizeQueue(q) << endl;

    // 9. LIBERATION MEMOIRE

    free(T);
    free(A);

    cout << "\nMemoire liberee." << endl;

    return 0;
}
