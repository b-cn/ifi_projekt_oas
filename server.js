const express = require('express');
const app = express();
const port = 3000;

app.use(express.static('public'));

app.listen(3000, '0.0.0.0', () => {
  console.log('Server läuft auf http://localhost:3000');
});