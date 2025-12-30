<?php
/**
 * Пример: Подсчитать количество входов в здание
 */

use Zitsky\GeoDesk\Features;

$features = new Features("switzerland");

// Найти здание
$building = $features->query("a[building]")->first();

if (!$building) {
    die("No building found\n");
}

echo "Building: " . ($building->tag("name") ?: "Unnamed") . "\n";

// Подсчитать входы
$entrances = $building->nodes("[entrance]");
$entranceCount = count($entrances);

echo "Number of entrances: " . $entranceCount . "\n";

foreach ($entrances as $entrance) {
    echo "  - Entrance";
    if ($entrance->tag("entrance")) {
        echo " (" . $entrance->tag("entrance") . ")";
    }
    echo "\n";
}

