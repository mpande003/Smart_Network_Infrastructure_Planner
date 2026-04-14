let network = null;

async function runAlgorithm(algo) {
    const nodes = document.getElementById('node-count').value;
    const edges = document.getElementById('edge-count').value;
    const src = document.getElementById('src-node').value;
    const dest = document.getElementById('dest-node').value;
    const cap = document.getElementById('knap-capacity').value;
    const status = document.getElementById('benchmark-info');

    status.innerText = `Executing ${algo}...`;

    try {
        const url = `/api/run?algo=${algo}&nodes=${nodes}&edges=${edges}&src=${src}&dest=${dest}&cap=${cap}`;
        const response = await fetch(url);
        if (!response.ok) throw new Error("Execution failed on server");
        
        const data = await response.json();
        
        if (algo === 'knapsack') {
            displayKnapsack(data);
        } else {
            displayGraph(data);
        }

        // Display Dijkstra path textually
        const pathResultBox = document.getElementById('path-result-box');
        const pathText = document.getElementById('path-text');
        
        if (algo === 'dijkstra' && data.path_sequence) {
            pathResultBox.style.display = 'block';
            pathText.innerHTML = data.path_sequence
                .map(id => `T${id}`)
                .join(' <span>→</span> ');
        } else {
            pathResultBox.style.display = 'none';
        }
        
        updateExplanation(algo, data);
        status.innerText = `Success: ${data.algorithm} solved.`;
    } catch (error) {
        console.error(error);
        status.innerText = "Error: Backend unreachable or file missing";
    }
}

function displayGraph(data) {
    document.getElementById('mst-view').style.display = 'block';
    document.getElementById('knapsack-view').style.display = 'none';

    // Update Stats
    document.getElementById('stat-cost').innerText = data.total_cost || data.total_distance || 0;
    document.getElementById('stat-time').innerText = data.execution_time.toFixed(4) + "ms";
    
    const elementsLabel = data.algorithm === "Dijkstra" ? "Path Hops" : "Edges";
    const elementsVal = data.algorithm === "Dijkstra" ? (data.graph_data.nodes.filter(n => n.color === "#e11d48").length) : data.edges_count;
    document.getElementById('algo-specific-stat').querySelector('.stat-label').innerText = elementsLabel;
    document.getElementById('stat-elements').innerText = elementsVal;

    // Build Graph
    const nodes = new vis.DataSet(data.graph_data.nodes);
    const edges = new vis.DataSet(data.graph_data.edges);

    const container = document.getElementById('network-map');
    const graphData = { nodes, edges };
    const options = {
        nodes: {
            shape: 'dot',
            size: 24,
            color: { 
                background: '#ffffff', 
                border: '#6366f1',
                highlight: { background: '#f5f3ff', border: '#4f46e5' }
            },
            font: { color: '#0f172a', size: 14, face: 'Inter', strokeWidth: 4, strokeColor: '#ffffff' },
            borderWidth: 3
        },
        edges: {
            color: { color: '#000000', highlight: '#6366f1' },
            font: { align: 'top', color: '#000000', size: 12, background: 'rgba(255,255,255,0.8)' },
            smooth: { enabled: true, type: 'continuous' }
        },
        physics: {
            enabled: true,
            barnesHut: { gravitationalConstant: -2000, centralGravity: 0.3, springLength: 120 },
            stabilization: { iterations: 100 }
        }
    };

    if (network) network.destroy();
    network = new vis.Network(container, graphData, options);
}

function displayKnapsack(data) {
    document.getElementById('mst-view').style.display = 'none';
    document.getElementById('knapsack-view').style.display = 'block';

    document.getElementById('knap-value').innerText = data.total_value.toFixed(2);
    const tbody = document.getElementById('knap-table-body');
    tbody.innerHTML = '';

    data.items.forEach(item => {
        const value = item.value.toFixed(2);
        const ratio = (item.ratio || (item.value / item.weight)).toFixed(2);
        tbody.innerHTML += `<tr><td>${item.name}</td><td>${item.weight}</td><td>${value}</td><td>${ratio}</td></tr>`;
    });
}

// Dynamic Explanation logic
function updateExplanation(algo, data) {
    const box = document.getElementById('algo-explanation-box');
    const title = document.getElementById('explain-title');
    const content = document.getElementById('explain-content');

    box.style.display = 'block';

    if (algo === 'kruskal') {
        title.innerText = `📘 1. Kruskal’s Algorithm (Tower Optimization)`;
        content.innerHTML = `
            <p><strong>Kruskal’s Algorithm</strong> is used to design an optimal network connecting all mobile towers with minimum total installation cost. Each tower is represented as a node and each possible connection between towers has an associated cost.</p>
            
            <p><strong>🔷 In Terms of Towers:</strong></p>
            <ul>
                <li><strong>Towers</strong> = Nodes</li>
                <li><strong>Cable connections</strong> = Edges</li>
                <li><strong>Cost of cable</strong> = Weight</li>
            </ul>

            <p><strong>🔷 Working (Real Meaning):</strong></p>
            <ul>
                <li>Select cheapest tower-to-tower connection</li>
                <li>Avoid redundant loops</li>
                <li>Ensure all towers are connected</li>
            </ul>

            <p><strong>🔷 Result:</strong></p>
            <p>👉 <strong>Final network:</strong> Fully connected towers with <strong>Minimum Total Cost (${data.total_cost})</strong>.</p>
        `;
    } else if (algo === 'prim') {
        title.innerText = `📘 2. Prim’s Algorithm (Tower Optimization)`;
        content.innerHTML = `
            <p><strong>Prim’s Algorithm</strong> is used to build the tower network starting from a single tower and expanding it by connecting nearby towers with minimum cost.</p>
            
            <p><strong>🔷 In Terms of Towers:</strong></p>
            <ul>
                <li>Start from one tower (e.g., main tower)</li>
                <li>Connect nearest tower</li>
                <li>Continue expanding</li>
            </ul>

            <p><strong>🔷 Working (Real Meaning):</strong></p>
            <ul>
                <li>Focus on local cheapest connections</li>
                <li>Grow network step-by-step</li>
            </ul>

            <p><strong>🔷 Result:</strong></p>
            <p>👉 <strong>Efficient expansion of tower network.</strong></p>
            <p style="background: #f1f5f9; padding: 0.5rem; border-radius: 0.4rem; font-style: italic;">
                <strong>🎯 Viva Line:</strong> "Prim connects towers progressively starting from one location."
            </p>
        `;
    } else if (algo === 'dijkstra') {
        title.innerText = `Strategic Insight: Dijkstra Routing`;
        content.innerHTML = `
            <p>The calculation identified a <strong>${data.total_distance}-unit distance</strong> path from Node ${data.source} to Node ${data.destination} across <strong>${data.path_sequence.length - 1} hops</strong>.</p>
            <ul>
                <li><strong>Latency Optimization</strong>: This represents the theoretical "speed of light" path for a data packet. Each hop adds processing lag, so minimizing the distance is key.</li>
                <li><strong>Application</strong>: Optimizing <strong>Core-to-Edge data delivery</strong> for 5G low-latency services like Remote Surgery or Autonomous Vehicle coordination.</li>
            </ul>
        `;
    } else if (algo === 'knapsack') {
        title.innerText = `📡 Fractional Knapsack (Tower Optimization)`;
        content.innerHTML = `
            <p><strong>🔷 What to Write (Theory):</strong></p>
            <p>In this project, Fractional Knapsack is used for optimal allocation of limited budget to upgrade mobile towers. Each tower has an upgrade cost and a benefit value, and the goal is to maximize total network performance within the given budget.</p>
            
            <p><strong>🔷 Mapping (VERY IMPORTANT ⭐):</strong></p>
            <table style="width: 100%; border-collapse: collapse; margin-top: 0.5rem; background: #fff; border-radius: 0.5rem; border: 1px solid var(--border);">
                <thead>
                    <tr style="border-bottom: 2px solid var(--border); background: #f8fafc;">
                        <th style="padding: 0.5rem; text-align: left;">Knapsack Concept</th>
                        <th style="padding: 0.5rem; text-align: left;">Tower Optimization Meaning</th>
                    </tr>
                </thead>
                <tbody>
                    <tr style="border-bottom: 1px solid var(--border);"><td style="padding: 0.5rem;"><strong>Item</strong></td><td style="padding: 0.5rem;">Mobile Tower</td></tr>
                    <tr style="border-bottom: 1px solid var(--border);"><td style="padding: 0.5rem;"><strong>Weight</strong></td><td style="padding: 0.5rem;">Upgrade Cost (₹)</td></tr>
                    <tr style="border-bottom: 1px solid var(--border);"><td style="padding: 0.5rem;"><strong>Value</strong></td><td style="padding: 0.5rem;">Signal Benefit / Users Served</td></tr>
                    <tr><td style="padding: 0.5rem;"><strong>Capacity</strong></td><td style="padding: 0.5rem;">Total Budget</td></tr>
                </tbody>
            </table>

            <p style="margin-top: 1.5rem;"><strong>🔷 Working (In Your Project):</strong></p>
            <ul>
                <li><strong>Calculate:</strong> Benefit-to-cost ratio = <code>Value / Cost</code></li>
                <li><strong>Sort:</strong> Towers in descending ratio</li>
                <li><strong>Select:</strong> Fully if budget allows ✅, Partially if limited ✅</li>
                <li><strong>Stop:</strong> When budget is exhausted</li>
            </ul>

            <p><strong>🔷 Real Meaning:</strong></p>
            <ul>
                <li>Towers giving maximum benefit at low cost are prioritized</li>
                <li>Budget is used efficiently (No wastage of resources)</li>
            </ul>

            <p><strong>🔷 Output Meaning:</strong></p>
            <ul>
                <li><strong>Selected towers:</strong> Which specific towers to upgrade</li>
                <li><strong>Total benefit:</strong> Overall network performance improvement</li>
            </ul>
        `;
    }
}

// Default run
window.onload = () => runAlgorithm('kruskal');
