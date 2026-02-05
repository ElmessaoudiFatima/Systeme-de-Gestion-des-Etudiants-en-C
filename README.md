<div align="center">

<img src="https://raw.githubusercontent.com/devicons/devicon/master/icons/c/c-original.svg" alt="C Logo" width="100"/>

### 📚 Système de Gestion des Étudiants

![C](https://img.shields.io/badge/C-00599C?style=flat-square&logo=c&logoColor=white)
![License](https://img.shields.io/badge/License-Academic-blue?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complet-success?style=flat-square)

</div>

---


Un système complet de gestion académique développé en C, offrant une interface en ligne de commande pour gérer les informations des étudiants et leurs performances académiques.

## 🎯 Objectif du Projet

Ce projet vise à fournir une solution efficace pour les institutions académiques afin de gérer les dossiers étudiants, incluant les informations personnelles, les notes, et la génération de rapports de performance.

## ✨ Fonctionnalités

### 👥 Gestion des Étudiants
- ➕ Ajouter de nouveaux étudiants (nom, prénom, âge, identifiant)
- ✏️ Modifier les informations existantes
- 🗑️ Supprimer des étudiants du système

### 📊 Gestion des Notes
- 📝 Saisir et enregistrer les notes par matière
- 🔄 Mettre à jour les notes existantes
- ❌ Supprimer des notes si nécessaire
- 🧮 Calcul automatique des moyennes

### 🔍 Recherche et Consultation
- 🆔 Recherche par identifiant étudiant
- 📛 Recherche par nom/prénom
- 🎂 Filtrage par âge
- 📋 Affichage détaillé des profils étudiants

### 📈 Génération de Rapports
- 📄 Rapport individuel par étudiant (notes + moyenne)
- 📊 Résumé de performance globale
- 📉 Statistiques académiques

### 💾 Persistance des Données
- 💿 Sauvegarde automatique dans des fichiers
- 🔄 Chargement des données au démarrage
- 🔒 Intégrité des données préservée

## 🛠️ Technologies Utilisées

- **Langage** : C (Standard C99)
- **Structures de données** : Listes chaînées, tableaux dynamiques
- **Système de fichiers** : Fichiers texte 
- **Interface** : Ligne de commande (CLI)

## 📋 Prérequis

- Compilateur GCC (version 7.0 ou supérieure)
- Système d'exploitation : Linux, macOS, ou Windows (avec MinGW)
- Make (optionnel, pour la compilation automatisée)

## 🚀 Installation et Compilation

### Compilation manuelle
```bash
# Cloner le dépôt
git clone https://github.com/ElmessaoudiFatima/Systeme-de-Gestion-des-Etudiants-en-C.git
cd Systeme-de-Gestion-des-Etudiants-en-C

# Compiler le programme
gcc -o Systeme-de-Gestion-des-Etudiants-en-C main.c -Wall -Wextra

# Exécuter
./Systeme-de-Gestion-des-Etudiants-en-C
```

### Avec Makefile
```bash
# Compiler
make

# Exécuter
make run

# Nettoyer les fichiers compilés
make clean
```

## 📖 Utilisation

### Menu Principal
```
===========================================
   SYSTÈME DE GESTION DES ÉTUDIANTS
===========================================
1. Ajouter un étudiant
2. Modifier un étudiant
3. Supprimer un étudiant
4. Rechercher un étudiant
5. Afficher tous les étudiants
6. Ajouter/Modifier des notes
7. Générer un rapport individuel
8. Générer un rapport global
9. Sauvegarder les données
0. Quitter
===========================================
Votre choix : _
```

### Exemple d'utilisation
```c
// Ajouter un étudiant
Nom : Alami
Prénom : Mohammed
Âge : 20
Identifiant : ET2024001

// Ajouter des notes
Mathématiques : 15.5
Physique : 14.0
Informatique : 17.5

// Moyenne calculée : 15.67
```

## 👥 Auteurs

- **ELMESSAOUDI Fatima** 
- **ESSEBAIY Aya** 

## 📄 Licence

Ce projet est développé dans un cadre académique pour l'Université.

## 📝 Notes de Version

### Version 1.0.0 (2024-2025)
- ✅ Interface CLI complète
- ✅ CRUD étudiants et notes
- ✅ Système de recherche multi-critères
- ✅ Génération de rapports
- ✅ Persistance des données

---

**Développé en C**
