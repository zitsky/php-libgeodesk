<?php
/**
 * Пример: Найти кинотеатры в радиусе 500 метров от точки
 * 
 * Координаты: Цюрих, Швейцария (8.5417, 47.3769)
 */

use Zitsky\GeoDesk\Features;

$features = new Features("switzerland");

// Найти кинотеатры в радиусе 500 метров
$cinemas = $features->query("na[amenity=cinema]")
    ->maxMetersFromLonLat(500, 8.5417, 47.3769);

echo "Cinemas within 500 meters:\n";
foreach ($cinemas as $cinema) {
    $name = $cinema->tag("name");
    if ($name) {
        echo "  - " . $name . "\n";
        if ($cinema->lon() && $cinema->lat()) {
            echo "    Location: " . $cinema->lon() . ", " . $cinema->lat() . "\n";
        }
    }
}

