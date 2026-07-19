FROM node:24-alpine
WORKDIR /app
COPY frontend/package*.json ./
RUN npm ci --omit=dev
COPY frontend/ ./
EXPOSE 3000
CMD ["node", "server.js"]