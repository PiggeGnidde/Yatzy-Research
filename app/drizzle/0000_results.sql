CREATE TABLE results (
 owner TEXT NOT NULL,
 game TEXT NOT NULL,
 played INTEGER NOT NULL,
 payload TEXT NOT NULL,
 PRIMARY KEY (owner,game)
);
--> statement-breakpoint
CREATE INDEX results_time ON results(owner,played DESC,game DESC);
