SELECT
    col.id,
    g.title,
    p.name AS platform_name,
    col.added_date,
    col.price,
    col.format,
    col.progress,
    col.score,
    col.note
FROM collection col
JOIN games g ON g.id = col.game_id
JOIN platforms p ON p.id = g.platform_id
ORDER BY col.added_date DESC, col.id;
