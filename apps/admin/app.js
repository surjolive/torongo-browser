const base = 'http://127.0.0.1:8080';
const health = document.querySelector('#health');
const documents = document.querySelector('#documents');
const crawler = document.querySelector('#crawler');
const audit = document.querySelector('#audit');

async function refresh() {
  try {
    const [healthResponse, crawlerResponse] = await Promise.all([
      fetch(`${base}/api/v1/health`), fetch(`${base}/api/v1/admin/crawler/status`)
    ]);
    if (!healthResponse.ok || !crawlerResponse.ok) {
      throw new Error('One or more TORONGO API endpoints returned an error');
    }
    const healthData = await healthResponse.json();
    const crawlerData = await crawlerResponse.json();
    health.textContent = healthData.status;
    health.className = 'health online';
    documents.textContent = healthData.indexed_documents;
    document.querySelector('#indexDocuments').textContent = healthData.indexed_documents;
    crawler.textContent = crawlerData.status;
  } catch (error) {
    health.textContent = 'offline';
    health.className = 'health offline';
  }
}

document.querySelectorAll('[data-action]').forEach(button => {
  button.addEventListener('click', async () => {
    try {
      const response = await fetch(`${base}/api/v1/admin/crawler/${button.dataset.action}`, { method: 'POST' });
      if (!response.ok) throw new Error(`Crawler API returned ${response.status}`);
      const data = await response.json();
      if (!data.ok) throw new Error(data.error);
      crawler.textContent = data.status;
      audit.textContent = `${new Date().toLocaleTimeString()}  crawler ${button.dataset.action}: ${data.status}`;
    } catch (error) {
      audit.textContent = error.message;
    }
  });
});

const viewNames = { overview: 'System overview', crawler: 'Crawler control', index: 'Search index', security: 'Security posture' };
document.querySelectorAll('[data-view]').forEach(button => {
  button.addEventListener('click', () => {
    document.querySelector('[data-view].active')?.classList.remove('active');
    document.querySelector('.view.active')?.classList.remove('active');
    button.classList.add('active');
    document.querySelector(`[data-page="${button.dataset.view}"]`).classList.add('active');
    document.querySelector('#pageTitle').textContent = viewNames[button.dataset.view];
  });
});

refresh();
setInterval(refresh, 5000);
