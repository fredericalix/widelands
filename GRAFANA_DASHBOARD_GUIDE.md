# Grafana Dashboard pour Widelands

Ce guide explique comment installer et utiliser le dashboard Grafana pour monitorer vos parties de Widelands.

## Prérequis

1. **Prometheus** installé et configuré
2. **node_exporter** avec textfile collector activé
3. **Grafana** installé
4. **Widelands** compilé avec l'exporteur Prometheus

## Installation Complète

### 1. Installer Prometheus

```bash
# macOS (Homebrew)
brew install prometheus

# Ou télécharger depuis https://prometheus.io/download/
```

Configuration Prometheus (`prometheus.yml`):
```yaml
global:
  scrape_interval: 30s
  evaluation_interval: 30s

scrape_configs:
  - job_name: 'widelands'
    static_configs:
      - targets: ['localhost:9100']
    scrape_interval: 30s
```

### 2. Installer node_exporter

```bash
# macOS (Homebrew)
brew install node_exporter

# Lancer avec textfile collector
node_exporter --collector.textfile.directory=/var/tmp
```

**Important:** Le répertoire textfile doit correspondre au chemin où Widelands écrit ses métriques.

### 3. Installer Grafana

```bash
# macOS (Homebrew)
brew install grafana

# Démarrer Grafana
brew services start grafana

# Accéder à Grafana: http://localhost:3000
# Login par défaut: admin / admin
```

### 4. Configuration de Grafana

#### a) Ajouter Prometheus comme Data Source

1. Aller dans **Configuration** (⚙️) → **Data Sources**
2. Cliquer sur **Add data source**
3. Sélectionner **Prometheus**
4. Configurer:
   - **Name:** Prometheus
   - **URL:** http://localhost:9090
   - **Scrape interval:** 30s
5. Cliquer sur **Save & Test**

#### b) Importer le Dashboard

1. Aller dans **Dashboards** (☰) → **Import**
2. Cliquer sur **Upload JSON file**
3. Sélectionner `grafana_dashboard_widelands.json`
4. Sélectionner la data source **Prometheus**
5. Cliquer sur **Import**

## Utilisation

### Lancer une session de monitoring

```bash
# 1. Démarrer node_exporter (si pas déjà lancé)
node_exporter --collector.textfile.directory=/var/tmp &

# 2. Démarrer Prometheus (si pas déjà lancé)
prometheus --config.file=prometheus.yml &

# 3. Lancer Widelands avec export activé
./widelands --prometheus-export=/var/tmp/widelands.prom

# 4. Accéder au dashboard Grafana
# http://localhost:3000/d/widelands-dashboard
```

### Navigation dans le Dashboard

Le dashboard est organisé en **5 sections** :

#### 1. **Overview - Economic Metrics**
- **Territory Size** : Comparaison de la taille du territoire entre joueurs
- **Productivity %** : Pourcentage de productivité moyenne
- **Buildings Count** : Nombre de bâtiments
- **Workers Count** : Nombre de workers
- **Total Wares** : Total de ressources en stock

#### 2. **Military Metrics**
- **Military Strength** : Force militaire comparative
- **Kill/Death Ratio** : Ratio K/D par joueur
- **Military Stats Summary** : Table récapitulative (kills, deaths, sites perdus/capturés)

#### 3. **Resources - Production & Consumption**
- **Production Rate** : Taux de production (items/min) pour les ressources clés
- **Consumption Rate** : Taux de consommation (items/min)
- **Resource Stock Levels** : Niveaux de stock actuels
- **Production Balance** : Balance production-consommation (négatif = déficit)

#### 4. **Naval Metrics**
- **Ships Count** : Nombre de navires
- **Naval Victories** : Victoires navales
- **Naval Losses** : Défaites navales

#### 5. **Player Comparison**
- Table comparative complète de tous les joueurs avec toutes les métriques

### Fonctionnalités du Dashboard

#### Filtrage par Joueur
En haut du dashboard, vous pouvez sélectionner un ou plusieurs joueurs spécifiques via le dropdown **Player**.

#### Auto-refresh
Le dashboard se rafraîchit automatiquement toutes les **30 secondes** (configurable en haut à droite).

#### Time Range
Vous pouvez ajuster la période d'observation en haut à droite (par défaut: dernière heure).

## Exemples de Requêtes PromQL Utiles

### Économie
```promql
# Croissance du territoire (fields/min)
deriv(widelands_player_land_size{player="1"}[10m]) * 60

# Productivité moyenne de tous les joueurs
avg(widelands_player_productivity) / 100
```

### Resources
```promql
# Ressources en déficit (consommation > production)
(rate(widelands_ware_consumed_total[5m]) > rate(widelands_ware_produced_total[5m])) * 60

# Top 5 des ressources les plus produites
topk(5, rate(widelands_ware_produced_total[5m]))
```

### Militaire
```promql
# Efficacité militaire (kills par point de force)
rate(widelands_player_kills_total[10m]) / widelands_player_military_strength

# Joueur dominant militairement
topk(1, widelands_player_military_strength)
```

### Comparaisons
```promql
# Classement des joueurs par territoire
sort_desc(widelands_player_land_size)

# Somme totale de ressources par joueur
sum by (player) (widelands_ware_stock)
```

## Personnalisation du Dashboard

### Ajouter un nouveau panel

1. Cliquer sur **Add Panel** en haut du dashboard
2. Sélectionner le type de visualisation (Graph, Gauge, Table, etc.)
3. Configurer la requête PromQL
4. Ajuster les options de display
5. Sauvegarder

### Modifier un panel existant

1. Cliquer sur le titre du panel → **Edit**
2. Modifier la requête, les options, etc.
3. Cliquer sur **Apply**

### Ajouter des alertes

1. Éditer un panel
2. Aller dans l'onglet **Alert**
3. Créer une règle d'alerte (ex: "stock de log < 10")
4. Configurer les notifications

## Troubleshooting

### Les métriques n'apparaissent pas

```bash
# Vérifier que Widelands écrit bien le fichier
ls -lh /var/tmp/widelands.prom
cat /var/tmp/widelands.prom

# Vérifier que node_exporter lit le fichier
curl http://localhost:9100/metrics | grep widelands

# Vérifier que Prometheus scrappe node_exporter
curl http://localhost:9090/api/v1/targets
```

### Dashboard vide

1. Vérifier que la data source Prometheus est bien configurée
2. Vérifier que vous avez une partie en cours dans Widelands
3. Attendre au moins 30 secondes pour le premier export
4. Vérifier la time range (doit inclure la période de jeu)

### Métriques manquantes pour certains joueurs

- Le joueur doit être actif dans la partie
- Certaines métriques ne s'affichent qu'après certains événements (ex: navires)
- Vérifier dans Explore → Prometheus que les labels `player` existent

### Performances

Si le dashboard est lent:
- Réduire la time range
- Augmenter l'intervalle de scrape
- Utiliser des recording rules pour pré-agréger les queries complexes

## Recording Rules (Optionnel)

Pour optimiser les performances, créer un fichier `prometheus_rules.yml`:

```yaml
groups:
  - name: widelands_aggregates
    interval: 30s
    rules:
      # Pré-calculer les taux de production
      - record: widelands:ware_production_rate:5m
        expr: rate(widelands_ware_produced_total[5m]) * 60

      # Pré-calculer les taux de consommation
      - record: widelands:ware_consumption_rate:5m
        expr: rate(widelands_ware_consumed_total[5m]) * 60

      # Balance production/consommation
      - record: widelands:ware_balance:5m
        expr: widelands:ware_production_rate:5m - widelands:ware_consumption_rate:5m

      # K/D ratio
      - record: widelands:player_kd_ratio
        expr: widelands_player_kills_total / (widelands_player_casualties_total > 0)
```

Puis référencer dans `prometheus.yml`:
```yaml
rule_files:
  - 'prometheus_rules.yml'
```

## Export du Dashboard

Pour partager votre dashboard:

```bash
# Export JSON depuis Grafana
# Dashboard → Settings → JSON Model → Copy to clipboard

# Ou utiliser l'API
curl -H "Authorization: Bearer YOUR_API_KEY" \
  http://localhost:3000/api/dashboards/uid/widelands-dashboard | jq .
```

## Ressources

- [Documentation Prometheus](https://prometheus.io/docs/)
- [Documentation Grafana](https://grafana.com/docs/)
- [PromQL Cheat Sheet](https://promlabs.com/promql-cheat-sheet/)
- [Widelands Prometheus Exporter Doc](doc/prometheus_exporter.md)

## Support

Pour des questions ou suggestions:
- Consulter `doc/prometheus_exporter.md` pour les détails techniques
- Créer une issue sur le repo Widelands avec le tag `prometheus`
