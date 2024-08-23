/* Copyright 2022-2024 RecBox, Inc.
 *
 * This file is part of the WebCP repository.
 *
 * WebCP is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by the 
 * Free Software Foundation, either version 3 of the License, or (at your option)
 * any later version.
 * 
 * WebCP is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 * 
 * You should have received a copy of the GNU General Public License along with
 * WebCP. If not, see <https://www.gnu.org/licenses/>.
 */

const express = require('express');
const path = require('path');

const app = express();


app.use(express.static('/home/requin/controller'));

// endpoints
app.get('/:endpointName', (req, res) => {
    const endpointName = req.params.endpointName;
    res.sendFile('/home/requin/controller/' + endpointName);
});

app.get('/', (req, res) => {
    const endpointName = req.params.endpointName;
    res.sendFile('/home/requin/controller/index.html');
});

// server
app.listen(3000, () => {
    console.log('listening on *:3000');
});
