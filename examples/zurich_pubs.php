<?php
/**
 * Пример: Найти все пабы в Цюрихе
 * 
 * Требуется GOL файл switzerland.gol
 * Создать его можно командой:
 * gol build switzerland switzerland-latest.osm.pbf
 */

use Zitsky\GeoDesk\Features;

// Открыть GOL файл
$features = new Features("switzerland");

// Найти Цюрих
$zurich = $features->query("a[boundary=administrative][admin_level=8][name:en=Zurich]")->one();

if (!$zurich) {
    die("Zurich not found!\n");
}

echo "Found Zurich: " . $zurich->tag("name") . "\n\n";

// Найти все пабы
$pubs = $features->query("na[amenity=pub]");

// Найти пабы в Цюрихе
echo "Pubs in Zurich:\n";
foreach ($pubs->within($zurich) as $pub) {
    $name = $pub->tag("name");
    if ($name) {
        echo "  - " . $name . "\n";
    }
}

