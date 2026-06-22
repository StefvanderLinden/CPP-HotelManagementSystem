const fetchBtn = document.getElementById('fetchBtn');
        const postBtn = document.getElementById('postBtn');
        const postInput = document.getElementById('postInput');
        const resultDiv = document.getElementById('result');

        // GET request
        fetchBtn.addEventListener('click', () => {
            resultDiv.textContent = 'Loading...';

            fetch('http://localhost:8080/hi')
                .then(response => {
                    if (!response.ok) {
                        throw new Error('Network response was not ok');
                    }
                    return response.text();
                })
                .then(data => {
                    resultDiv.textContent = data;
                })
                .catch(error => {
                    resultDiv.textContent = 'Error: ' + error.message;
                });
        });

        // POST request
        postBtn.addEventListener('click', () => {
            const value = postInput.value;
            resultDiv.textContent = 'Loading...';

            fetch('http://localhost:8080/post', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json'
                },
                body: JSON.stringify({ message: value })
            })
                .then(response => {
                    if (!response.ok) {
                        throw new Error('Network response was not ok');
                    }
                    return response.text();
                })
                .then(data => {
                    resultDiv.textContent = data;
                })
                .catch(error => {
                    resultDiv.textContent = 'Error: ' + error.message;
                });
        });
