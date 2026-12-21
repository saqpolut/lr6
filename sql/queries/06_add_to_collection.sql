INSERT INTO collection (game_id, added_date, price, format, progress, score, note)
VALUES ($1, $2, $3, $4, $5, $6, $7)
RETURNING id;