const patients = [];
let nextArrival = 0;

function addPatient() {
    const nameInput = document.getElementById('name');
    const ageInput = document.getElementById('age');
    const severityInput = document.getElementById('severity');

    const name = nameInput.value.trim();
    const age = parseInt(ageInput.value, 10);
    const severity = parseInt(severityInput.value, 10);

    if (!name) {
        alert('Please enter a patient name.');
        return;
    }
    if (Number.isNaN(age) || age <= 0) {
        alert('Please enter a valid patient age.');
        return;
    }
    if (Number.isNaN(severity) || severity < 1 || severity > 10) {
        alert('Please enter a severity between 1 and 10.');
        return;
    }

    patients.push({
        name,
        age,
        severity,
        arrival_time: nextArrival++,
    });

    nameInput.value = '';
    ageInput.value = '';
    severityInput.value = '';
    updateWaitingList();
}

function allocateBeds() {
    const bedsInput = document.getElementById('beds');
    const beds = parseInt(bedsInput.value, 10);

    if (Number.isNaN(beds) || beds < 0) {
        alert('Please enter a valid number of beds.');
        return;
    }
    if (patients.length === 0) {
        alert('No patients to allocate beds to.');
        return;
    }

    const sortedPatients = [...patients].sort((a, b) => {
        if (b.severity !== a.severity) {
            return b.severity - a.severity;
        }
        return a.arrival_time - b.arrival_time;
    });

    const allocatedCount = Math.min(beds, sortedPatients.length);
    const allocatedPatients = sortedPatients.slice(0, allocatedCount);
    const waitingPatients = sortedPatients.slice(allocatedCount);

    const allocatedList = document.getElementById('allocatedList');
    const waitingList = document.getElementById('waitingList');

    allocatedList.innerHTML = '';
    waitingList.innerHTML = '';

    allocatedPatients.forEach(p => {
        const item = document.createElement('li');
        item.textContent = `${p.name} | Age: ${p.age} | Severity: ${p.severity}`;
        allocatedList.appendChild(item);
    });

    waitingPatients.forEach(p => {
        const item = document.createElement('li');
        item.textContent = `${p.name} | Age: ${p.age} | Severity: ${p.severity}`;
        waitingList.appendChild(item);
    });

    if (waitingPatients.length === 0) {
        const item = document.createElement('li');
        item.textContent = 'No patients are waiting.';
        waitingList.appendChild(item);
    }
}

function updateWaitingList() {
    const waitingList = document.getElementById('waitingList');
    waitingList.innerHTML = '';

    if (patients.length === 0) {
        const item = document.createElement('li');
        item.textContent = 'No patients added yet.';
        waitingList.appendChild(item);
        return;
    }

    patients.forEach(p => {
        const item = document.createElement('li');
        item.textContent = `${p.name} | Age: ${p.age} | Severity: ${p.severity}`;
        waitingList.appendChild(item);
    });
}

window.addEventListener('DOMContentLoaded', () => {
    updateWaitingList();
});
