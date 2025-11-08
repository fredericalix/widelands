# Plan de Développement - Exporteur Prometheus pour Widelands

**Branche:** `feature/prometheus-exporter`
**Objectif:** Exporter les statistiques de jeu (inventaires, stocks) au format Prometheus via fichier texte
**Approche:** Textfile collector (Option A)

---

## 📋 Vue d'ensemble

### Architecture
```
Widelands Game
    └─> CmdCalculateStatistics::execute() [30s]
        └─> PrometheusExporter::export_metrics()
            └─> Écrit /path/to/widelands.prom (atomic)
                └─> node_exporter textfile collector
                    └─> Prometheus scrape
```

### Périmètre
- ✅ Métriques par joueur uniquement
- ✅ Fréquence : 30 secondes (échantillonnage existant)
- ✅ Stocks de wares et workers
- ✅ Métriques générales (buildings, land, productivity, military)
- ✅ Configuration via flag `--prometheus-export=<path>`
- ✅ Écriture atomique (fichier .tmp puis rename)
- ❌ Pas de métriques par économie/warehouse (simplification)
- ❌ Pas de serveur HTTP embarqué

---

## 🗂️ Fichiers à créer/modifier

### Nouveaux fichiers
1. **`src/logic/prometheus_exporter.h`**
   - Classe `PrometheusExporter`
   - Méthode `export_metrics(const Game&, const std::string& path)`
   - Helpers pour formattage Prometheus

2. **`src/logic/prometheus_exporter.cc`**
   - Implémentation de l'export
   - Écriture atomique du fichier
   - Gestion d'erreurs (permissions, disque plein)

3. **`doc/prometheus_exporter.md`** (optionnel)
   - Documentation utilisateur
   - Exemples de configuration
   - Exemples de requêtes PromQL

### Fichiers à modifier
1. **`src/wlapplication.h`**
   - Ajouter membre `std::string prometheus_export_path_`
   - Getter `const std::string& prometheus_export_path() const`

2. **`src/wlapplication.cc`**
   - Parser l'argument `--prometheus-export=<path>`
   - Stocker dans `prometheus_export_path_`

3. **`src/logic/game.h`**
   - Ajouter getter `const std::string& prometheus_export_path() const`
   - (délègue à WLApplication)

4. **`src/logic/game.cc`**
   - Implémenter getter

5. **`src/commands/cmd_calculate_statistics.cc`**
   - Inclure `prometheus_exporter.h`
   - Appeler export si path configuré

6. **`src/logic/CMakeLists.txt`**
   - Ajouter `prometheus_exporter.cc` aux sources

7. **`src/logic/player.h`** (si nécessaire)
   - Ajouter méthode helper `get_current_ware_stock(DescriptionIndex)` si manquante
   - Ajouter méthode helper `get_current_worker_stock(DescriptionIndex)` si manquante

---

## 📊 Métriques à exporter

### Format Prometheus
```prometheus
# HELP widelands_ware_stock Current stock of wares per player
# TYPE widelands_ware_stock gauge
widelands_ware_stock{player="1",ware="log"} 42

# HELP widelands_ware_produced_total Total wares produced per player
# TYPE widelands_ware_produced_total counter
widelands_ware_produced_total{player="1",ware="log"} 1250

# HELP widelands_ware_consumed_total Total wares consumed per player
# TYPE widelands_ware_consumed_total counter
widelands_ware_consumed_total{player="1",ware="log"} 1100

# HELP widelands_worker_stock Current stock of workers per player
# TYPE widelands_worker_stock gauge
widelands_worker_stock{player="1",worker="lumberjack"} 5

# HELP widelands_player_workers_total Total workers for player
# TYPE widelands_player_workers_total gauge
widelands_player_workers_total{player="1"} 42

# HELP widelands_player_buildings Total buildings for player
# TYPE widelands_player_buildings gauge
widelands_player_buildings{player="1"} 28

# HELP widelands_player_land_size Territory size for player
# TYPE widelands_player_land_size gauge
widelands_player_land_size{player="1"} 450

# HELP widelands_player_productivity Average productivity for player (0-100)
# TYPE widelands_player_productivity gauge
widelands_player_productivity{player="1"} 78

# HELP widelands_player_military_strength Military strength for player
# TYPE widelands_player_military_strength gauge
widelands_player_military_strength{player="1"} 1250

# HELP widelands_player_casualties_total Total casualties for player
# TYPE widelands_player_casualties_total counter
widelands_player_casualties_total{player="1"} 12

# HELP widelands_player_kills_total Total kills for player
# TYPE widelands_player_kills_total counter
widelands_player_kills_total{player="1"} 8

# HELP widelands_player_ships Total ships for player
# TYPE widelands_player_ships gauge
widelands_player_ships{player="1"} 3
```

### Labels
- `player` : Numéro du joueur (1-8)
- `ware` : Nom du ware (log, granite, fish, etc.)
- `worker` : Nom du worker (lumberjack, miner, soldier, etc.)

---

## 🔧 Détails d'implémentation

### Phase 1 : Infrastructure de base
1. ✅ Créer branche git
2. ⏳ Créer fichiers headers/sources vides
3. ⏳ Ajouter parsing argument `--prometheus-export`
4. ⏳ Tester que l'argument est bien capturé

### Phase 2 : Export basique
5. ⏳ Implémenter `PrometheusExporter::export_metrics()` - version minimale
6. ⏳ Exporter uniquement `widelands_player_buildings` pour test
7. ⏳ Hook dans `CmdCalculateStatistics::execute()`
8. ⏳ Tester écriture fichier avec build debug
9. ⏳ Valider format Prometheus (promtool check metrics)

### Phase 3 : Métriques complètes
10. ⏳ Ajouter export des stocks de wares
11. ⏳ Ajouter export des stocks de workers
12. ⏳ Ajouter métriques générales (land_size, workers, productivity)
13. ⏳ Ajouter métriques militaires (casualties, kills, strength)
14. ⏳ Ajouter métriques navales (ships)
15. ⏳ Ajouter production/consommation totales (counters)

### Phase 4 : Robustesse
16. ⏳ Gestion d'erreurs (permissions, disque plein, path invalide)
17. ⏳ Écriture atomique (fichier .tmp puis rename)
18. ⏳ Logging approprié (log_info si export ok, log_warn si erreur)
19. ⏳ Tests avec plusieurs joueurs
20. ⏳ Tests avec tribus différentes (Atlanteans, Barbarians, etc.)

### Phase 5 : Documentation & polish
21. ⏳ Créer doc/prometheus_exporter.md
22. ⏳ Mettre à jour CLAUDE.md avec info export
23. ⏳ Ajouter exemples de dashboards Grafana (optionnel)
24. ⏳ Tests de performance (overhead < 10ms)

### Phase 6 : Validation finale
25. ⏳ Build release + test
26. ⏳ Test avec node_exporter + Prometheus réels
27. ⏳ Vérifier pas de memory leaks (valgrind ou ASAN)
28. ⏳ Code review et cleanup
29. ⏳ Commit final + push

---

## 🧪 Tests à effectuer

### Tests unitaires (optionnel)
- [ ] Helper functions de formatage
- [ ] Échappement des labels Prometheus
- [ ] Gestion des wares avec noms spéciaux

### Tests d'intégration
- [ ] Lancer une partie solo, vérifier export après 30s
- [ ] Lancer une partie multi-joueurs, vérifier métriques par joueur
- [ ] Tester avec `--prometheus-export` non spécifié (pas de crash)
- [ ] Tester avec path invalide (erreur logguée, jeu continue)
- [ ] Tester avec disque plein (simulé)
- [ ] Vérifier format avec `promtool check metrics <file>`
- [ ] Scrapper avec Prometheus réel

### Tests de performance
- [ ] Mesurer temps d'export (doit être < 10ms)
- [ ] Vérifier pas d'impact sur framerate
- [ ] Tester avec grandes parties (8 joueurs, 200+ buildings)

---

## 📝 Exemple de configuration

### Lancer Widelands avec export
```bash
./widelands --prometheus-export=/var/lib/node_exporter/textfile_collector/widelands.prom
```

### Configuration node_exporter
```bash
# /etc/systemd/system/node_exporter.service
ExecStart=/usr/local/bin/node_exporter \
  --collector.textfile.directory=/var/lib/node_exporter/textfile_collector
```

### Configuration Prometheus
```yaml
scrape_configs:
  - job_name: 'widelands'
    static_configs:
      - targets: ['localhost:9100']  # node_exporter
    scrape_interval: 30s
```

### Exemples de requêtes PromQL
```promql
# Stock total de logs pour joueur 1
widelands_ware_stock{player="1",ware="log"}

# Taux de production de nourriture
rate(widelands_ware_produced_total{ware="fish"}[5m])

# Croissance du territoire
delta(widelands_player_land_size[10m])

# Efficacité militaire (kills / casualties)
widelands_player_kills_total / widelands_player_casualties_total
```

---

## 🐛 Problèmes potentiels & solutions

### Problème : Noms de wares avec caractères spéciaux
**Solution :** Échapper ou remplacer caractères invalides pour Prometheus labels

### Problème : Trop de métriques (performance)
**Solution :** Filtrage optionnel par catégorie (`--prometheus-export-wares-only`)

### Problème : Parties sauvegardées/reprises
**Solution :** Les counters restent cohérents (valeurs absolues)

### Problème : Joueur éliminé
**Solution :** Continuer à exporter métriques (valeurs figées)

---

## 🎯 Critères de succès

- ✅ Fichier `.prom` généré toutes les 30s quand option activée
- ✅ Format valide (passe `promtool check metrics`)
- ✅ Toutes les métriques prévues sont présentes
- ✅ Pas de crash/régression sur gameplay normal
- ✅ Overhead < 10ms par export
- ✅ Fonctionne avec node_exporter + Prometheus
- ✅ Documentation claire pour utilisateurs
- ✅ Code suit le style Google C++ (passe codecheck)

---

## 📅 Timeline estimée

- **Phase 1-2 :** 2-3h (infrastructure + export basique)
- **Phase 3 :** 2-3h (métriques complètes)
- **Phase 4 :** 1-2h (robustesse)
- **Phase 5 :** 1h (documentation)
- **Phase 6 :** 1-2h (validation)

**Total estimé :** 7-11 heures de développement

---

## 🔗 Références

- [Prometheus Exposition Format](https://prometheus.io/docs/instrumenting/exposition_formats/)
- [Prometheus Best Practices - Metric Naming](https://prometheus.io/docs/practices/naming/)
- [Node Exporter Textfile Collector](https://github.com/prometheus/node_exporter#textfile-collector)
- Widelands codebase:
  - `src/logic/player.h` - Player statistics
  - `src/logic/game.h` - General statistics
  - `src/commands/cmd_calculate_statistics.cc` - Sampling trigger
