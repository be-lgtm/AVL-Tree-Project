#include <iostream>
#include <algorithm>
#include <iomanip>
#include <time.h>
#include <fstream>
#include <vector>
#include <cctype>
using namespace std;

// Classe représentant un nœud de l'arbre AVL
template <typename T>
class Noeud {
public:
    T valeur;
    Noeud* fg;
    Noeud* fd;
    int hauteur;

    Noeud(T val) {
        valeur = val;
        fg = nullptr;
        fd = nullptr;
        hauteur = 1;
    }
};

// Classe représentant l'arbre AVL
template <typename T>
class AVL {
private:
    Noeud<T>* racine;

    // Retourne la hauteur
    int calculerHauteur(Noeud<T>* n) {
        return (n == nullptr) ? 0 : n->hauteur;
    }

    // Facteur d'équilibre = hg - hd
    int obtenirFacteurEquilibre(Noeud<T>* n) {
        return (n == nullptr) ? 0 : calculerHauteur(n->fg) - calculerHauteur(n->fd);
    }

    // Rotation à droite
    Noeud<T>* rotationDroite(Noeud<T>* y) {
        Noeud<T>* x = y->fg;
        Noeud<T>* z = x->fd;

        x->fd = y;
        y->fg = z;

        y->hauteur = max(calculerHauteur(y->fg), calculerHauteur(y->fd)) + 1;
        x->hauteur = max(calculerHauteur(x->fg), calculerHauteur(x->fd)) + 1;

        return x;
    }

    // Rotation à gauche
    Noeud<T>* rotationGauche(Noeud<T>* x) {
        Noeud<T>* y = x->fd;
        Noeud<T>* z = y->fg;

        y->fg = x;
        x->fd = z;

        x->hauteur = max(calculerHauteur(x->fg), calculerHauteur(x->fd)) + 1;
        y->hauteur = max(calculerHauteur(y->fg), calculerHauteur(y->fd)) + 1;

        return y;
    }

    // Équilibrer l'arbre
    Noeud<T>* equilibrer(Noeud<T>* noeud) {
        if (noeud == nullptr)
            return noeud;

        noeud->hauteur = 1 + max(calculerHauteur(noeud->fg), calculerHauteur(noeud->fd));

        int balance = obtenirFacteurEquilibre(noeud);

        // Cas LL (Left-Left)
        if (balance > 1 && obtenirFacteurEquilibre(noeud->fg) >= 0) {
            return rotationDroite(noeud);
        }

        // Cas LR (Left-Right)
        if (balance > 1 && obtenirFacteurEquilibre(noeud->fg) < 0) {
            noeud->fg = rotationGauche(noeud->fg);
            return rotationDroite(noeud);
        }

        // Cas RR (Right-Right)
        if (balance < -1 && obtenirFacteurEquilibre(noeud->fd) <= 0) {
            return rotationGauche(noeud);
        }

        // Cas RL (Right-Left)
        if (balance < -1 && obtenirFacteurEquilibre(noeud->fd) > 0) {
            noeud->fd = rotationDroite(noeud->fd);
            return rotationGauche(noeud);
        }

        return noeud;
    }

    // Insérer puis équilibrer
    Noeud<T>* inserer(Noeud<T>* noeud, T valeur) {
        if (noeud == nullptr)
            return new Noeud<T>(valeur);

        if (valeur < noeud->valeur)
            noeud->fg = inserer(noeud->fg, valeur);
        else if (valeur > noeud->valeur)
            noeud->fd = inserer(noeud->fd, valeur);
        else
            return noeud; // Valeur déjà existante

        return equilibrer(noeud);
    }

    // Trouver le nœud avec la valeur minimale
    Noeud<T>* noeudValeurMin(Noeud<T>* noeud) {
        Noeud<T>* courant = noeud;
        while (courant->fg != nullptr)
            courant = courant->fg;
        return courant;
    }

    // Supprimer un nœud
    Noeud<T>* supprimer(Noeud<T>* racine, T valeur) {
        if (racine == nullptr)
            return racine;

        if (valeur < racine->valeur)
            racine->fg = supprimer(racine->fg, valeur);
        else if (valeur > racine->valeur)
            racine->fd = supprimer(racine->fd, valeur);
        else {
            // Nœud avec un seul enfant ou pas d'enfant
            if ((racine->fg == nullptr) || (racine->fd == nullptr)) {
                Noeud<T>* temp = racine->fg ? racine->fg : racine->fd;

                if (temp == nullptr) {
                    temp = racine;
                    racine = nullptr;
                } else {
                    *racine = *temp;
                }
                delete temp;
            } else {
                // Nœud avec deux enfants
                Noeud<T>* temp = noeudValeurMin(racine->fd);
                racine->valeur = temp->valeur;
                racine->fd = supprimer(racine->fd, temp->valeur);
            }
        }

        if (racine == nullptr)
            return racine;

        return equilibrer(racine);
    }

    // Parcours en ordre
    void parcoursInfixe(Noeud<T>* racine) {
        if (racine != nullptr) {
            parcoursInfixe(racine->fg);
            cout << racine->valeur << " ";
            parcoursInfixe(racine->fd);
        }
    }

    // Rechercher une valeur
    bool rechercher(Noeud<T>* racine, T valeur) {
        if (racine == nullptr)
            return false;
        if (racine->valeur == valeur)
            return true;
        if (valeur < racine->valeur)
            return rechercher(racine->fg, valeur);
        return rechercher(racine->fd, valeur);
    }

    // Compter les nœuds
    int compterNoeuds(Noeud<T>* noeud) {
        if (noeud == nullptr)
            return 0;
        return 1 + compterNoeuds(noeud->fg) + compterNoeuds(noeud->fd);
    }

    // Libérer la mémoire
    void libererArbre(Noeud<T>* noeud) {
        if (noeud != nullptr) {
            libererArbre(noeud->fg);
            libererArbre(noeud->fd);
            delete noeud;
        }
    }

public:
    AVL() {
        racine = nullptr;
    }

    ~AVL() {
        libererArbre(racine);
    }

    void inserer(T valeur) {
        racine = inserer(racine, valeur);
    }

    void supprimer(T valeur) {
        racine = supprimer(racine, valeur);
    }

    void afficher() {
        cout << "Parcours infixe : ";
        parcoursInfixe(racine);
        cout << endl;
    }

    bool rechercher(T valeur) {
        return rechercher(racine, valeur);
    }

    int compterNoeuds() {
        return compterNoeuds(racine);
    }

    int obtenirHauteur() {
        return calculerHauteur(racine);
    }
};

// Programme principal de démonstration
int main() {
    clock_t debut, fin;
    double tInsertIter, tSearchIter, tDeletIter;
    char caractere;
    AVL<char> A;
    vector<char> valeursTest;
    int totalCaracteres = 0;
    int caracteresTraites = 0;

    // MODIFICATION: Utilisez un chemin relatif ou absolu selon votre configuration
    string cheminFichier = "Dictionnaire.txt";

    ifstream fichier(cheminFichier);
    if (!fichier) {
        cerr << "Impossible d'ouvrir le fichier '" << cheminFichier << "' !" << endl;
        cerr << "Assurez-vous que le fichier existe dans le repertoire du projet." << endl;
        return 1;
    }

    cout << "========================================" << endl;
    cout << "   TRAITEMENT DE CARACTERES - AVL TREE" << endl;
    cout << "========================================\n" << endl;
    cout << "Lecture du fichier en cours..." << endl;

    // Insertion - Lecture caractère par caractère
    debut = clock();
    while (fichier.get(caractere)) {
        totalCaracteres++;

        // Filtrer uniquement les lettres et chiffres
        if (isalnum(caractere)) {
            caractere = tolower(caractere); // Convertir en minuscule
            valeursTest.push_back(caractere);
            A.inserer(caractere);
            caracteresTraites++;
        }
    }
    fin = clock();
    tInsertIter = double(fin - debut) / CLOCKS_PER_SEC;
    fichier.close();

    cout << "\n--- STATISTIQUES DU FICHIER ---" << endl;
    cout << "Caracteres TOTAUX dans le fichier : " << totalCaracteres << endl;
    cout << "Caracteres TRAITES (alphanumeriques) : " << caracteresTraites << endl;
    cout << "Caracteres UNIQUES dans l'arbre : " << A.compterNoeuds() << endl;
    cout << "Hauteur de l'arbre AVL : " << A.obtenirHauteur() << endl;

    // Recherche de tous les caractères traités
    debut = clock();
    int compteur = 0;
    for (const char& val : valeursTest) {
        if (A.rechercher(val)) compteur++;
    }
    fin = clock();
    tSearchIter = double(fin - debut) / CLOCKS_PER_SEC;

    // Suppression de tous les caractères
    debut = clock();
    for (const char& val : valeursTest) {
        A.supprimer(val);
    }
    fin = clock();
    tDeletIter = double(fin - debut) / CLOCKS_PER_SEC;

    cout << "\nArbre apres suppression (devrait etre vide) : ";
    A.afficher();

    // Résultats de performance
    cout << fixed << setprecision(7);
    cout << "\n============================================" << endl;
    cout << "        RESULTATS DE PERFORMANCE" << endl;
    cout << "============================================" << endl;
    cout << "Caracteres traites        : " << caracteresTraites << endl;
    cout << "Caracteres uniques        : " << A.compterNoeuds() << endl;
    cout << "Caracteres trouves        : " << compteur << " / " << caracteresTraites << endl;
    cout << "\n--- TEMPS D'EXECUTION ---" << endl;
    cout << "Insertion totale          : " << tInsertIter << " sec" << endl;
    cout << "Recherche totale          : " << tSearchIter << " sec" << endl;
    cout << "Suppression totale        : " << tDeletIter << " sec" << endl;

    cout << "\n--- TEMPS MOYEN PAR OPERATION ---" << endl;
    if (caracteresTraites > 0) {
        cout << "Insertion (par caractere) : " << (tInsertIter / caracteresTraites) * 1000000 << " µs" << endl;
        cout << "Recherche (par caractere) : " << (tSearchIter / caracteresTraites) * 1000000 << " µs" << endl;
        cout << "Suppression (par caractere) : " << (tDeletIter / caracteresTraites) * 1000000 << " µs" << endl;
    }

    cout << "\n--- EFFICACITE ---" << endl;
    cout << "Taux de caracteres traites : " << fixed << setprecision(2)
         << (double(caracteresTraites) / totalCaracteres * 100) << "%" << endl;
    cout << "Taux de compression (uniques/total) : "
         << (double(A.compterNoeuds()) / caracteresTraites * 100) << "%" << endl;
    cout << "============================================" << endl;

    return 0;
}
