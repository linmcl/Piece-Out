# projet_LOA_2024

## Description du projet

Ce projet est le projet final du cours de Langages à Objet Avancé, basé sur le jeu Piece Out. Il inclut toutes les spécifications demandées dans le sujet. Le projet comprend un menu textuel dans le terminal, ainsi que des niveaux jouables dans une fenêtre SFML. Pour modéliser ce projet, nous avons utilisé une variété de patrons de conception tels que le MVC (Modèle-Vue-Contrôleur), Flyweight, la fabrique statique et les Builders.

De plus pour une majoriter du code du model nous avons implementer des tests unitaires pour éviter un maximum regression des fonctionnalité.  


## Executer le projet

```bash
make
```

Une fois le projet lancé, il faut entrer le numéro d'un niveau ou quitter (en utilisant les commandes e, q, exit, quit).

Cela ouvrira une fenêtre avec le niveau sélectionné.

Il suffit de fermer la fenêtre pour revenir au menu principal ou changer de niveau.

## Développeurs

Michel LIN, Mattyas MARQUES MARTINS

## Execution des tests

```bash
make tests
```

Pour chaque fichier de test il y a sommaire et a la toute fin il y a un sommaire des réussite de tout les tests effectué.

Il y a un total de 35 tests