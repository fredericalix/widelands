# Prometheus Metrics Exporter for Widelands

This document describes how to use the Prometheus metrics exporter built into Widelands.

## Overview

The Prometheus exporter allows you to monitor game statistics in real-time using Prometheus and Grafana. Metrics are exported every 30 seconds (synchronized with the game's internal statistics sampling) and written to a text file in Prometheus exposition format.

## Quick Start

### 1. Enable metrics export

Launch Widelands with the `--prometheus-export` argument:

```bash
./widelands --prometheus-export=/tmp/widelands.prom
```

The exporter will create/update the specified file every 30 seconds with current game statistics.

### 2. Configure node_exporter

Use Prometheus [node_exporter](https://github.com/prometheus/node_exporter) with the textfile collector:

```bash
# Start node_exporter with textfile collector directory
node_exporter --collector.textfile.directory=/tmp
```

**Important:** Place the metrics file (`widelands.prom`) in the textfile collector directory.

### 3. Configure Prometheus

Add node_exporter to your Prometheus configuration:

```yaml
# prometheus.yml
scrape_configs:
  - job_name: 'widelands'
    static_configs:
      - targets: ['localhost:9100']  # node_exporter default port
    scrape_interval: 30s  # Match Widelands export frequency
```

### 4. View metrics in Prometheus

Access Prometheus UI (typically `http://localhost:9090`) and query metrics:

```promql
# Example queries
widelands_ware_stock{player="1",ware="log"}
widelands_player_nr_buildings{player="1"}
rate(widelands_ware_produced_total{ware="fish"}[5m])
```

## Exported Metrics

### General Player Metrics

| Metric | Type | Description |
|--------|------|-------------|
| `widelands_player_land_size` | gauge | Territory size (number of fields owned) |
| `widelands_player_nr_workers` | gauge | Total number of workers |
| `widelands_player_nr_buildings` | gauge | Total number of buildings |
| `widelands_player_nr_wares` | gauge | Total number of wares in stock |
| `widelands_player_productivity` | gauge | Average productivity (0-10000, divide by 100 for percentage) |

**Labels:** `player` (player number 1-8)

### Military Metrics

| Metric | Type | Description |
|--------|------|-------------|
| `widelands_player_military_strength` | gauge | Current military strength |
| `widelands_player_casualties_total` | counter | Total soldiers lost |
| `widelands_player_kills_total` | counter | Total enemy soldiers killed |
| `widelands_player_msites_lost_total` | counter | Total military sites lost |
| `widelands_player_msites_defeated_total` | counter | Total enemy military sites defeated |
| `widelands_player_civil_blds_lost_total` | counter | Total civilian buildings lost |
| `widelands_player_civil_blds_defeated_total` | counter | Total enemy civilian buildings defeated |

**Labels:** `player`

### Naval Metrics

| Metric | Type | Description |
|--------|------|-------------|
| `widelands_player_nr_ships` | gauge | Total number of ships |
| `widelands_player_naval_victories_total` | counter | Total naval battles won |
| `widelands_player_naval_losses_total` | counter | Total naval battles lost |

**Labels:** `player`

### Ware Metrics

| Metric | Type | Description |
|--------|------|-------------|
| `widelands_ware_stock` | gauge | Current stock of specific ware |
| `widelands_ware_produced_total` | counter | Total wares produced since game start |
| `widelands_ware_consumed_total` | counter | Total wares consumed since game start |

**Labels:** `player`, `ware` (internal name like "log"), `ware_descname` (display name like "Log")

### Worker Metrics

| Metric | Type | Description |
|--------|------|-------------|
| `widelands_worker_stock` | gauge | Current stock of specific worker type |

**Labels:** `player`, `worker` (internal name like "lumberjack"), `worker_descname` (display name like "Lumberjack")

### Exporter Health

| Metric | Type | Description |
|--------|------|-------------|
| `widelands_exporter_up` | gauge | Always 1 when exporter is functioning |

## Example Queries

### Resource Management

```promql
# Stock of logs for player 1
widelands_ware_stock{player="1",ware="log"}

# Production rate of fish over last 5 minutes
rate(widelands_ware_produced_total{player="1",ware="fish"}[5m])

# Consumption vs production ratio for wheat
(
  rate(widelands_ware_consumed_total{player="1",ware="wheat"}[5m])
  /
  rate(widelands_ware_produced_total{player="1",ware="wheat"}[5m])
)

# All wares in deficit (consumption > production)
(
  rate(widelands_ware_consumed_total[5m])
  >
  rate(widelands_ware_produced_total[5m])
)
```

### Economy Monitoring

```promql
# Territory growth rate
deriv(widelands_player_land_size{player="1"}[10m])

# Worker utilization trend
rate(widelands_player_nr_workers{player="1"}[5m])

# Productivity average across all players
avg(widelands_player_productivity) / 100

# Buildings constructed per minute
rate(widelands_player_nr_buildings[5m])
```

### Military Analysis

```promql
# Kill/death ratio
widelands_player_kills_total / widelands_player_casualties_total

# Military efficiency (kills per military strength point)
rate(widelands_player_kills_total[10m]) / widelands_player_military_strength

# Military sites lost vs defeated comparison
(
  widelands_player_msites_defeated_total
  -
  widelands_player_msites_lost_total
)
```

### Multi-Player Comparison

```promql
# Rank players by territory size
sort_desc(widelands_player_land_size)

# Player with highest productivity
topk(1, widelands_player_productivity)

# Total wares comparison between players
sum by (player) (widelands_ware_stock)
```

## Grafana Dashboard Ideas

### Economy Dashboard

- **Territory Map:** Line graph showing `widelands_player_land_size` over time for all players
- **Resource Stocks:** Stacked area chart of top wares by stock level
- **Production vs Consumption:** Dual-axis line graph comparing production and consumption rates
- **Worker Distribution:** Pie chart of worker types by stock

### Military Dashboard

- **Strength Comparison:** Bar gauge showing `widelands_player_military_strength` per player
- **Battle Statistics:** Table with kills, casualties, K/D ratio
- **Site Control:** Stat panels for military sites lost/defeated
- **Combat Timeline:** Timeline showing when battles occurred (casualties spikes)

### Performance Dashboard

- **Productivity Trend:** Line graph of `widelands_player_productivity` over time
- **Growth Metrics:** Single stat panels showing buildings, workers, land growth rates
- **Economic Health:** Singlestat showing ratio of production to consumption
- **Alerts:** Alert list for deficit wares or low productivity

## Troubleshooting

### Metrics file not created

1. Check file path permissions - Widelands must have write access
2. Verify `--prometheus-export` argument is correctly specified
3. Check Widelands logs for error messages
4. Ensure you're in an active game (not main menu)

### Metrics not updating

- Metrics update every 30 seconds - wait for next sample
- File is written atomically (`.tmp` then renamed) - may appear to skip updates
- Check that the game is not paused

### Prometheus not scraping metrics

1. Verify node_exporter is reading the textfile collector directory:
   ```bash
   curl http://localhost:9100/metrics | grep widelands
   ```
2. Check Prometheus targets page (`http://localhost:9090/targets`)
3. Ensure scrape_interval matches export frequency (30s)
4. Verify file path in textfile collector directory

### Missing metrics for some players

- Player must be active in the game (not eliminated/disconnected)
- Some metrics only populate after certain events (e.g., naval metrics require ships)
- Check that `get_player(p)` returns valid player in logs

### High cardinality warnings

- Each ware/worker type creates separate time series
- Different tribes have different wares (e.g., Barbarians vs Empire)
- Consider using recording rules to pre-aggregate high-cardinality queries

## Performance Considerations

### Export Overhead

- Export runs every 30 seconds, taking <10ms typically
- File I/O is asynchronous to game logic
- No impact on gameplay performance

### Metrics Volume

Approximate metric counts per player:
- ~15 general/military/naval metrics
- ~40-60 ware metrics (varies by tribe)
- ~20-30 worker metrics (varies by tribe)

**Total:** ~75-105 time series per player

For 4-player game: **~300-400 time series**

### Storage Requirements

- Each metric sample: ~100 bytes
- Export every 30s: 2 samples/minute
- Retention: Depends on Prometheus configuration

**Example:** 4-player game, 2-hour session, 30-day retention
- Samples: 300 series × 240 samples/hour × 2 hours = ~144k samples
- Stored: 144k samples × 30 days = ~4.3M samples
- Disk: ~430 MB (uncompressed)

Prometheus typically achieves 10:1 compression ratio: **~43 MB** for 30 days.

## Advanced Usage

### Filtering Specific Wares

Edit `prometheus_exporter.cc` to export only desired wares:

```cpp
// Only export food-related wares
const std::vector<std::string> food_wares = {"fish", "meat", "bread", "beer"};
for (DescriptionIndex ware_idx : tribe.wares()) {
    const std::string ware_name = tribe.get_ware_descr(ware_idx)->name();
    if (std::find(food_wares.begin(), food_wares.end(), ware_name) != food_wares.end()) {
        // Export this ware
    }
}
```

### Custom Metrics

Add custom metrics by modifying `prometheus_exporter.cc`:

```cpp
// Export game time
file << "# HELP widelands_game_time_seconds Game time in seconds\n";
file << "# TYPE widelands_game_time_seconds gauge\n";
file << "widelands_game_time_seconds " << game.get_gametime().get() / 1000 << "\n";
```

### Recording Rules

Reduce query load with Prometheus recording rules:

```yaml
# prometheus_rules.yml
groups:
  - name: widelands_aggregates
    interval: 30s
    rules:
      # Pre-calculate production rates
      - record: widelands:ware_production_rate:5m
        expr: rate(widelands_ware_produced_total[5m])

      # Total economy size per player
      - record: widelands:player_economy_size:total
        expr: |
          widelands_player_nr_buildings
          + widelands_player_nr_workers
          + widelands_player_land_size / 100
```

## Integration Examples

### Alerting

Example alert for resource shortage:

```yaml
# prometheus_alerts.yml
groups:
  - name: widelands_alerts
    rules:
      - alert: ResourceShortage
        expr: widelands_ware_stock{ware="log"} < 10
        for: 2m
        labels:
          severity: warning
        annotations:
          summary: "Player {{ $labels.player }} low on {{ $labels.ware }}"
          description: "Stock: {{ $value }}"

      - alert: NegativeProduction
        expr: |
          rate(widelands_ware_consumed_total[5m])
          >
          rate(widelands_ware_produced_total[5m]) * 1.2
        for: 3m
        labels:
          severity: warning
        annotations:
          summary: "Player {{ $labels.player }} consuming {{ $labels.ware }} faster than producing"
```

### External Monitoring

Export to other systems using Prometheus remote_write or federation.

## License

This exporter is part of Widelands and follows the same GPL v2+ license.

## Contributing

See main Widelands CONTRIBUTING.md for code contributions.

Metrics suggestions and dashboard examples are welcome!
